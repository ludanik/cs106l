#include "class.h"

Pizza::Pizza(std::string topping, std::string size) {
    this->topping = topping;
    this->size = size;
    this->apply_sauce();
}

Pizza::Pizza() {
    this->topping = "pepperoni";
    this->size = "medium";
    this->apply_sauce();
}

void Pizza::apply_sauce() {
    this->sauce = "tomato sauce";
}

void Pizza::set_sauce(std::string sauce) {
    this->sauce = sauce;
}

std::string Pizza::get_sauce() const {
    return this->sauce;
}