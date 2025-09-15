#include <iostream>
#include <thread>
#include <mutex>
#include <queue>
#include <vector>
#include <string>
#include <condition_variable>
#include <chrono>
#include <atomic>

// Enum for order type
enum class OrderType { BUY, SELL };

// Struct to represent an order
struct Order {
    int id;
    OrderType type;
    int quantity;
    double price;
};

// Thread-safe queue for orders
class OrderQueue {
private:
    std::queue<Order> q;
    std::mutex mtx;
    std::condition_variable cv;

public:
    void push(const Order& order) {
        std::lock_guard<std::mutex> lock(mtx);
        q.push(order);
        cv.notify_one();
    }

    bool pop(Order& order) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this]() { return !q.empty(); });
        order = q.front();
        q.pop();
        return true;
    }

    bool empty() {
        std::lock_guard<std::mutex> lock(mtx);
        return q.empty();
    }
};

// Simple order book
class OrderBook {
private:
    std::vector<Order> buyOrders;
    std::vector<Order> sellOrders;
    std::mutex mtx;

public:
    void processOrder(const Order& order) {
        std::lock_guard<std::mutex> lock(mtx);
        if (order.type == OrderType::BUY) {
            buyOrders.push_back(order);
            matchOrders();
        } else {
            sellOrders.push_back(order);
            matchOrders();
        }
    }

    void matchOrders() {
        // Match first buy with first sell if price conditions are met
        while (!buyOrders.empty() && !sellOrders.empty()) {
            if (buyOrders.front().price >= sellOrders.front().price) {
                int qty = std::min(buyOrders.front().quantity, sellOrders.front().quantity);
                std::cout << "Matched Order: BUY " << buyOrders.front().id
                          << " with SELL " << sellOrders.front().id
                          << " | Qty: " << qty 
                          << " | Price: " << sellOrders.front().price << std::endl;

                buyOrders.front().quantity -= qty;
                sellOrders.front().quantity -= qty;

                if (buyOrders.front().quantity == 0) buyOrders.erase(buyOrders.begin());
                if (sellOrders.front().quantity == 0) sellOrders.erase(sellOrders.begin());
            } else {
                break; // Prices don't match
            }
        }
    }
};

// Function to simulate order generation
void generateOrders(OrderQueue& orderQueue, int startId, int numOrders) {
    for (int i = 0; i < numOrders; ++i) {
        Order order;
        order.id = startId + i;
        order.type = (i % 2 == 0) ? OrderType::BUY : OrderType::SELL;
        order.quantity = 1 + rand() % 10;
        order.price = 100 + rand() % 50; // Price between 100-149
        orderQueue.push(order);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

// Worker thread to process orders from queue
void processOrders(OrderQueue& orderQueue, OrderBook& orderBook, std::atomic<bool>& done) {
    while (!done || !orderQueue.empty()) {
        Order order;
        if (orderQueue.pop(order)) {
            orderBook.processOrder(order);
        }
    }
}

int main() {
    OrderQueue orderQueue;
    OrderBook orderBook;
    std::atomic<bool> done(false);

    // Start worker threads
    std::thread worker1(processOrders, std::ref(orderQueue), std::ref(orderBook), std::ref(done));
    std::thread worker2(processOrders, std::ref(orderQueue), std::ref(orderBook), std::ref(done));

    // Generate orders
    generateOrders(orderQueue, 1, 20);

    done = true; // signal workers to finish

    worker1.join();
    worker2.join();

    std::cout << "All orders processed." << std::endl;

    return 0;
}
