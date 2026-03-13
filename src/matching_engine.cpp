#include <iostream>
#include <map>
#include <vector>
#include <chrono>

struct Order {
    uint64_t id;
    double price;
    uint32_t quantity;
    bool is_buy;
};

class OrderBook {
private:
    std::map<double, std::vector<Order>, std::greater<double>> bids;
    std::map<double, std::vector<Order>> asks;

public:
    void add_order(Order order) {
        if (order.is_buy) bids[order.price].push_back(order);
        else asks[order.price].push_back(order);
    }

    void execute_match() {
        if (bids.empty() || asks.empty()) return;
        auto best_bid = bids.begin();
        auto best_ask = asks.begin();
        if (best_bid->first >= best_ask->first) {
            std::cout << "Match found at price: " << best_ask->first << std::endl;
        }
    }
};

int main() {
    OrderBook ob;
    ob.add_order({1, 150.25, 100, true});
    ob.add_order({2, 150.10, 50, false});
    ob.execute_match();
    return 0;
}