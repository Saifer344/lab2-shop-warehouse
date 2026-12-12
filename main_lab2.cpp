#include <iostream>
#include <memory>
#include <vector>

#include "Warehouse.h"
#include "ProductFactory.h"
#include "OrderManager.h"
#include "OrderItem.h"
#include "CourierDelivery.h"
#include "PickupDelivery.h"
#include "PostDelivery.h"
#include "DeliveryProxy.h"
#include "PercentageDiscount.h"
#include "CashbackDiscount.h"
#include "FreeDeliveryDiscount.h"
#include "GiftDiscount.h"

using namespace std;

class ConsoleOrderLogger : public OrderObserver {
public:
    void onStatusChanged(const Order& order,
                         OrderStatus oldStatus,
                         OrderStatus newStatus) override {
        cout << "[ConsoleLogger] Order #" << order.getId()
             << " (" << order.getClientName() << "): "
             << orderStatusToString(oldStatus) << " -> "
             << orderStatusToString(newStatus) << endl;
    }
};

int main() {
    try {
        SmartphoneFactory smartphoneFactory;
        LaptopFactory laptopFactory;
        TShirtFactory tshirtFactory;
        MilkFactory milkFactory;
        BreadFactory breadFactory;

        Warehouse warehouse(20);

        warehouse.addProduct(smartphoneFactory.createProduct(
            1, "Samsung", Price(50000), Quantity(10), Weight(0.2)));
        warehouse.addProduct(laptopFactory.createProduct(
            2, "Lenovo", Price(80000), Quantity(5), Weight(2.5)));
        warehouse.addProduct(tshirtFactory.createProduct(
            3, "Nike T-shirt", Price(3000), Quantity(20), Weight(0.3)));
        warehouse.addProduct(milkFactory.createProduct(
            5, "Milk", Price(100), Quantity(50), Weight(1.0)));
        warehouse.addProduct(breadFactory.createProduct(
            6, "Bread", Price(80), Quantity(30), Weight(0.5)));

        cout << "=== Lab 2: Orders, Delivery, Discounts ===" << endl << endl;

        OrderManager manager(5);
        ConsoleOrderLogger consoleLogger;

        cout << "SCENARIO 1: Create order + items + percentage discount" << endl;

        Order& order1 = manager.createOrder("Ivan");
        order1.subscribe(&consoleLogger);

        Product* phone = warehouse.findById(1);
        Product* laptop = warehouse.findById(2);

        order1.addItem(OrderItem(
            phone->getId(), phone->getName(),
            phone->getPrice(), phone->getWeight(),
            Quantity(1)));

        order1.addItem(OrderItem(
            laptop->getId(), laptop->getName(),
            laptop->getPrice(), laptop->getWeight(),
            Quantity(1)));

        order1.applyDiscount(make_unique<PercentageDiscount>(10));

        order1.show();
        cout << endl;

        cout << "SCENARIO 2: DeliveryProxy (calculate / cache hit / reject)" << endl;

        auto courier = make_unique<CourierDelivery>();
        DeliveryProxy proxy(move(courier));

        try {
            Price cost1 = proxy.getCost(order1);
            cout << "First getCost: " << cost1.getValue() << endl;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }

        try {
            Price cost2 = proxy.getCost(order1);
            cout << "Second getCost (should be cache): " << cost2.getValue() << endl;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }

        order1.setDelivery(proxy.clone());

        Order& heavyOrder = manager.createOrder("Petr");
        Product* milk = warehouse.findById(5);
        heavyOrder.addItem(OrderItem(
            milk->getId(), milk->getName(),
            milk->getPrice(), milk->getWeight(),
            Quantity(25)));

        auto courier2 = make_unique<CourierDelivery>();
        DeliveryProxy proxyHeavy(move(courier2));

        try {
            proxyHeavy.getCost(heavyOrder);
        } catch (const exception& e) {
            cout << "Heavy order courier: " << e.what() << endl;
        }

        auto post = make_unique<PostDelivery>();
        DeliveryProxy proxyPost(move(post));
        try {
            proxyPost.getCost(heavyOrder);
        } catch (const exception& e) {
            cout << "Heavy order post: " << e.what() << endl;
        }

        auto pickup = make_unique<PickupDelivery>();
        DeliveryProxy proxyPickup(move(pickup));
        Price pickupCost = proxyPickup.getCost(heavyOrder);
        cout << "Heavy order pickup cost: " << pickupCost.getValue() << endl;
        cout << endl;

        cout << "SCENARIO 3: Four discount strategies" << endl;

        Order& order2 = manager.createOrder("Anna");
        order2.addItem(OrderItem(
            phone->getId(), phone->getName(),
            phone->getPrice(), phone->getWeight(),
            Quantity(2)));

        order2.applyDiscount(make_unique<PercentageDiscount>(10));
        order2.applyDiscount(make_unique<CashbackDiscount>(5));
        order2.applyDiscount(make_unique<FreeDeliveryDiscount>());

        OrderItem gift(999, "Free sticker", Price(0), Weight(0.01), Quantity(1));
        order2.applyDiscount(make_unique<GiftDiscount>(gift));

        auto courier3 = make_unique<CourierDelivery>();
        order2.setDelivery(make_unique<DeliveryProxy>(move(courier3)));

        order2.recalculateDiscounts();
        order2.show();
        cout << endl;

        cout << "Re-calculate discounts (should skip gift/cashback side effects):" << endl;
        order2.recalculateDiscounts();
        order2.show();
        cout << endl;

        cout << "SCENARIO 4: Pay / re-pay / cancel / active limit" << endl;

        order1.pay();
        try {
            order1.pay();
        } catch (const exception& e) {
            cout << "Second pay blocked: " << e.what() << endl;
        }

        order2.pay();

        manager.showStatistics();
        cout << endl;

        order2.cancel();
        manager.showStatistics();
        cout << endl;

        for (int i = 0; i < 4; ++i) {
            Order& o = manager.createOrder("Ivan");
            o.addItem(OrderItem(
                phone->getId(), phone->getName(),
                phone->getPrice(), phone->getWeight(),
                Quantity(1)));
        }
        try {
            manager.createOrder("Ivan");
        } catch (const exception& e) {
            cout << "Limit reached: " << e.what() << endl;
        }
        cout << endl;

        cout << "SCENARIO 5: Unsubscribe observer" << endl;
        order1.unsubscribe(&consoleLogger);
        order1.ship();
        order1.deliver();
        cout << endl;

        manager.showStatistics();
        cout << endl;

        cout << "=== All scenarios finished ===" << endl;

    } catch (const exception& error) {
        cout << "Error: " << error.what() << endl;
    }

    return 0;
}
