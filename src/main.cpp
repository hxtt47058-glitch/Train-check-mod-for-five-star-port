
#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <algorithm>

enum class CargoType {
    Empty,
    Cash,
    Gold,
    Supercar,
    Supplies
};

std::string cargoName(CargoType cargo) {
    switch (cargo) {
        case CargoType::Cash: return "Cash";
        case CargoType::Gold: return "Gold";
        case CargoType::Supercar: return "Supercar";
        case CargoType::Supplies: return "Supplies";
        default: return "Empty container";
    }
}

class TrainCheck {
private:
    std::mt19937 rng{std::random_device{}()};

public:
    CargoType generateCargo() {
        std::uniform_int_distribution<int> roll(1, 100);
        int result = roll(rng);

        if (result <= 10) return CargoType::Supercar;
        if (result <= 25) return CargoType::Gold;
        if (result <= 50) return CargoType::Cash;
        if (result <= 85) return CargoType::Supplies;

        return CargoType::Empty;
    }

    void inspectTrain(int containers) {
        for (int i = 1; i <= containers; ++i) {
            CargoType cargo = generateCargo();

            std::cout << "\nContainer " << i << "\n";
            std::cout << "Is there a supercar? ";

            if (cargo == CargoType::Supercar)
                std::cout << "HAAN!\n";
            else
                std::cout << "NA!\n";

            std::cout << "Actual cargo: "
                      << cargoName(cargo) << "\n";
        }
    }
};

int main() {
    TrainCheck mod;

    std::cout << "=== TRAIN CHECK V0.1 ===\n";
    std::cout << "Cargo Generator Prototype\n";

    int containers;

    std::cout << "Number of containers (1-30): ";
    std::cin >> containers;

    if (containers < 1 || containers > 30) {
        std::cout << "Invalid container count!\n";
        return 1;
    }

    mod.inspectTrain(containers);

    return 0;
}
