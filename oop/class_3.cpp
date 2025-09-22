// Using interfaces (Abstract Base class)

class ButtonListener {
    public:
    virtual void onPress() = 0;
    virtual ~ButtonListener() {}
};

class Button {
    public:
    Button(int pin) : pin_(pin), listener_(nullptr) {}
    void setListener(ButtonListener* l) { listener_ = l; }

    void poll() {
        // if pressed:
        if (listener_) {
            listener_ -> onPress();
        }
    }

    private:
    int pin_;
    ButtonListener * listener_;
};