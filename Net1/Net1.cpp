#include <vector>
#include <iostream>
#include <utility>
template<typename T>
void move_vectors(std::vector<T>& src1, std::vector<T>& src2)
{
    src2 = std::move(src1);
}

int main()
{
    std::vector <std::string> one = { "test_string1", "test_string2" };
    std::vector <std::string> two;
    move_vectors(one, two);
    std::cout << two.size();
}

