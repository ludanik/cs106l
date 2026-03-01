#include <string>

class Pizza {
    private:
        std::string topping;
        std::string size;
        std::string sauce;
        void apply_sauce();
    public:
        Pizza(std::string topping, std::string size);
        Pizza();
        void set_sauce(std::string sauce);
        std::string get_sauce() const;
};