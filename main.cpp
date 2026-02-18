#include <iostream>
#include <semaphore>
#include <thread>

#include "Car.h"
const int GenerateSemaphoreCount() { return 1 + rand() % 5; }
const int SEMAPHORE_COUNT = GenerateSemaphoreCount();
std::counting_semaphore<6> sem(SEMAPHORE_COUNT);
const int PARKING_SPOTS = 3;

int main() {
    std::vector<Car> cars = {
        {"Skoda Kodiaq", "BH4323KM"},
        {"Toyota Camry", "AA1234BB"},
        {"BMW X5", "KA5678CD"},
        {"Ford Focus", "EF9012GH"},
        {"Honda Civic", "IJ3456KL"},
        {"Audi A6", "MN7890OP"},
        {"Volkswagen Golf", "QR1234ST"}
    };


    std::vector<std::thread> threads;
    for (auto &car: cars)
        threads.emplace_back(&Car::AcquireParkingSpace, &car, std::ref(sem));

    for (auto &t: threads)
        t.join();


    return 0;
}
