#pragma once
#include <string>
#include <vector>

class Order {
public:
    class Line {
    public:
        int productId;
        int quantity;
        double unitPrice;   // cena sztuki w chwili zakupu

        Line(int productId, int quantity, double unitPrice)
            : productId(productId), quantity(quantity), unitPrice(unitPrice) {}

        double value() const { return quantity * unitPrice; }
    };

private:
    int id;
    int customerId;
    std::string date;
    std::vector<Line> lines;

public:
    Order(int id, int customerId, const std::string& date)
        : id(id), customerId(customerId), date(date) {}

    void addLine(int productId, int quantity, double unitPrice) {
        lines.push_back(Line(productId, quantity, unitPrice));
    }

    int getId() const { return id; }
    int getCustomerId() const { return customerId; }
    const std::string& getDate() const { return date; }
    const std::vector<Line>& getLines() const { return lines; }

    double total() const {
        double sum = 0;
        for (const Line& line : lines) sum += line.value();
        return sum;
    }
};