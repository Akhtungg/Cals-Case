#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class PricingStrategy {
public:
    virtual ~PricingStrategy() = default;
    virtual double calculatePrice(double basePrice) const = 0;
};

class RegularPricing : public PricingStrategy {
public:
    double calculatePrice(double basePrice) const override {
        return basePrice;
    }
};

class VIPPricing : public PricingStrategy {
public:
    double calculatePrice(double basePrice) const override {
        return basePrice * 1.5;
    }
};

class Observer {
protected:
    int id;
public:
    Observer(int observerId = 0) : id(observerId) {}
    virtual void update(const std::string& message) = 0;
    virtual ~Observer() = default;
};

class BookingObserver : public Observer {
public:
    BookingObserver(int observerId = 0) : Observer(observerId) {}
    
    void update(const std::string& message) override {
        std::cout << "[Observer " << id << "] Booking notification: " << message << std::endl;
    }
};

class BookingConfig {
private:
    double priceMultiplier = 1.0;
    static BookingConfig* instance;
    
    BookingConfig() {}
    
    BookingConfig(const BookingConfig&) = delete;
    BookingConfig& operator=(const BookingConfig&) = delete;

public:
    static BookingConfig* getInstance() {
        if (!instance) {
            instance = new BookingConfig();
        }
        return instance;
    }

    void setPriceMultiplier(double multiplier) {
        priceMultiplier = multiplier;
    }

    double getPriceMultiplier() const {
        return priceMultiplier;
    }
};

BookingConfig* BookingConfig::instance = nullptr;

class BookingFacade {
private:
    std::vector<Observer*> observers;
    PricingStrategy* pricingStrategy;
    
public:
    BookingFacade() : pricingStrategy(nullptr) {}

    void addObserver(Observer* observer) {
        observers.push_back(observer);
    }
    
    void removeObserver(Observer* observer) {
        observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
    }
    
    void setPricingStrategy(PricingStrategy* strategy) {
        if (pricingStrategy != strategy) {
            delete pricingStrategy;
            pricingStrategy = strategy;
        }
    }
    
    void bookRoom(const std::string& guestName, int roomNumber, double basePrice, 
                  PricingStrategy* strategy) {
        PricingStrategy* previousStrategy = pricingStrategy;

        pricingStrategy = strategy;
        
        BookingConfig* config = BookingConfig::getInstance();
        double finalPrice = pricingStrategy->calculatePrice(basePrice) * config->getPriceMultiplier();
        
        std::string message = "Client " + guestName + " booked room " + 
                             std::to_string(roomNumber) + " at price " + 
                             std::to_string(finalPrice) + " rubles.";
        
        for (Observer* observer : observers) {
            observer->update(message);
        }
    }
    
    ~BookingFacade() {
        delete pricingStrategy;
    }
};

int main() {
    // Инициализация конфигурации
    BookingConfig::getInstance()->setPriceMultiplier(1.1);
    
    // Создание стратегий ценообразования
    RegularPricing regularPricing;
    VIPPricing vipPricing;
    
    // Создание фасада для бронирования
    BookingFacade bookingFacade;
    
    // Создание наблюдателей с id
    BookingObserver observer1(1);
    BookingObserver observer2(2);
    
    // Добавление наблюдателей в фасад
    bookingFacade.addObserver(&observer1);
    bookingFacade.addObserver(&observer2);
    
    // Пример бронирования для обычного клиента
    bookingFacade.bookRoom("Ivan Petrov", 101, 1000.0, &regularPricing);
    
    // Пример бронирования для VIP клиента
    bookingFacade.bookRoom("Anna Sidorova", 201, 1000.0, &vipPricing);
    
    return 0;
}