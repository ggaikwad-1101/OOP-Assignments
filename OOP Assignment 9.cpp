#include <iostream>
#include <vector>
#include <memory>
#include <string>

// Base Class: Holds common vehicle information
class Vehicle {
protected:
    std::string regNumber;
    std::string brand;
    int year;

public:
    Vehicle(std::string reg, std::string br, int yr)
        : regNumber(std::move(reg)), brand(std::move(br)), year(yr) {}

    // Virtual destructor is essential when deleting derived objects via base pointers
    virtual ~Vehicle() = default;

    std::string getRegNumber() const { return regNumber; }

    // Virtual function overridden by derived classes
    virtual void displayDetails() const {
        std::cout << "Reg No: " << regNumber 
                  << " | Brand: " << brand 
                  << " | Year: " << year;
    }
};

// Derived Class 1: Passenger Cars
class Car : public Vehicle {
private:
    int seatingCapacity;
    std::string fuelType;

public:
    Car(std::string reg, std::string br, int yr, int seats, std::string fuel)
        : Vehicle(std::move(reg), std::move(br), yr), 
          seatingCapacity(seats), fuelType(std::move(fuel)) {}

    void displayDetails() const override {
        std::cout << "[CAR]   ";
        Vehicle::displayDetails();
        std::cout << " | Seats: " << seatingCapacity 
                  << " | Fuel: " << fuelType << '\n';
    }
};

// Derived Class 2: Heavy Cargo Trucks
class Truck : public Vehicle {
private:
    double maxLoadTons;
    int numAxles;

public:
    Truck(std::string reg, std::string br, int yr, double load, int axles)
        : Vehicle(std::move(reg), std::move(br), yr), 
          maxLoadTons(load), numAxles(axles) {}

    void displayDetails() const override {
        std::cout << "[TRUCK] ";
        Vehicle::displayDetails();
        std::cout << " | Max Load: " << maxLoadTons << " tons"
                  << " | Axles: " << numAxles << '\n';
    }
};

// Derived Class 3: Public Transit Buses
class Bus : public Vehicle {
private:
    int passengerCapacity;
    bool isDoubleDecker;

public:
    Bus(std::string reg, std::string br, int yr, int capacity, bool doubleDecker)
        : Vehicle(std::move(reg), std::move(br), yr), 
          passengerCapacity(capacity), isDoubleDecker(doubleDecker) {}

    void displayDetails() const override {
        std::cout << "[BUS]   ";
        Vehicle::displayDetails();
        std::cout << " | Capacity: " << passengerCapacity 
                  << " | Type: " << (isDoubleDecker ? "Double-Decker" : "Standard") << '\n';
    }
};

// Manager Class: Organizes and operates on all vehicle records
class TransportSystem {
private:
    std::vector<std::unique_ptr<Vehicle>> fleet;

public:
    void addVehicle(std::unique_ptr<Vehicle> vehicle) {
        fleet.push_back(std::move(vehicle));
    }

    void displayAllRecords() const {
        std::cout << "\n--- Fleet Records (" << fleet.size() << " vehicles) ---\n";
        for (const auto& v : fleet) {
            v->displayDetails(); // Dynamic dispatch calls the exact derived method
        }
    }

    void searchByReg(const std::string& reg) const {
        for (const auto& v : fleet) {
            if (v->getRegNumber() == reg) {
                std::cout << "\nRecord Found:\n";
                v->displayDetails();
                return;
            }
        }
        std::cout << "\nNo vehicle found with registration: " << reg << '\n';
    }
};

int main() {
    TransportSystem system;

    // Adding diverse vehicle types into a single unified collection
    system.addVehicle(std::make_unique<Car>("MH12AB1234", "Toyota", 2023, 5, "Hybrid"));
    system.addVehicle(std::make_unique<Truck>("MH14XY9876", "Tata", 2021, 18.5, 4));
    system.addVehicle(std::make_unique<Bus>("MH01CD4567", "Volvo", 2022, 55, false));

    system.displayAllRecords();
    system.searchByReg("MH14XY9876");

    return 0;
}