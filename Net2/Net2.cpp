#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

class big_integer {
private:
    std::string value;

public:
    big_integer(std::string str) : value(std::move(str)) {}

    big_integer(big_integer&& other) noexcept : value(std::move(other.value)) {
        std::cout << "[Move Constructor called]\n";
    }

    big_integer& operator=(big_integer&& other) noexcept {
        std::cout << "[Move Assignment called]\n";
        if (this != &other) {
            value = std::move(other.value);
        }
        return *this;
    }

    big_integer(const big_integer&) = default;
    big_integer& operator=(const big_integer&) = default;

    big_integer operator+(const big_integer& other) const {
        std::string res = "";
        int i = value.length() - 1;
        int j = other.value.length() - 1;
        int carry = 0;

        while (i >= 0 || j >= 0 || carry) {
            int sum = carry;
            if (i >= 0) sum += value[i--] - '0';
            if (j >= 0) sum += other.value[j--] - '0';

            res += std::to_string(sum % 10);
            carry = sum / 10;
        }

        std::reverse(res.begin(), res.end());
        return big_integer(std::move(res));
    }

    big_integer operator*(int multiplier) const {
        if (multiplier == 0) return big_integer("0");
        if (multiplier == 1) return *this;

        std::string res = "";
        int carry = 0;

        for (int i = value.length() - 1; i >= 0 || carry; --i) {
            long long current = carry + (i >= 0 ? (long long)(value[i] - '0') * multiplier : 0);
            res += std::to_string(current % 10);
            carry = current / 10;
        }

        std::reverse(res.begin(), res.end());
        return big_integer(std::move(res));
    }

    friend std::ostream& operator<<(std::ostream& os, const big_integer& bi) {
        os << bi.value;
        return os;
    }
};

int main() {
    auto number1 = big_integer("114575");
    auto number2 = big_integer("78524");

    auto result = number1 + number2;
    std::cout << "Sum result: " << result << std::endl; 

    auto multiplied = number1 * 2;
    std::cout << "Multiply result: " << multiplied << std::endl; 

    big_integer move_target = std::move(number1);

    return 0;
}