//
// Created by user on 2/18/2026.
//
#ifndef PRACTICE_18_02_26_CAR_H
#define PRACTICE_18_02_26_CAR_H
#include <iostream>
#include <random>
#include <semaphore>
#include <string>


class Car {
    const std::string ID;
    std::string name;
    std::string number;

    static std::string GenerateID(const size_t length);

public:
    Car(std::string name, std::string number)
        : ID(GenerateID(10)), name(std::move(name)), number(std::move(number)) {
    };
    void GetToParking() const { std::cout << "Car " << ID << " arrived at the parking!\n"; }
    void AcquireParkingSpace(std::counting_semaphore<6>& sem) const;
    void Print() const;
};


#endif //PRACTICE_18_02_26_CAR_H
