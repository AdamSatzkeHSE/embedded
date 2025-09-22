// Static Polymorphism (CRTP)
// --> Polymorphism without virtual functions; zero runtime cost


template <typename Derived>
class ButtonBase {
    public:
    void poll() {
        // Read pin
        static_cast<Derived *> (this) -> handlePress();
    }
};

class MyButton : public ButtonBase<MyButton> {
    public:
    void handlePress() {
        // do something
    }
};
