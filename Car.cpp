//
// Created by user on 2/18/2026.
//

#include "Car.h"

#include <iostream>
#include <mutex>
#include <sstream>
#include <thread>

std::mutex m;

std::string Car::GenerateID(size_t length) {
    const std::string characters = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    std::random_device random_device;
    std::mt19937 generator(random_device());
    std::uniform_int_distribution<> distribution(0, characters.size() - 1);

    std::string random_string;
    for (size_t i = 0; i < length; ++i) {
        random_string += characters[distribution(generator)];
    }

    return random_string;
}

void Car::AcquireParkingSpace(std::counting_semaphore<6> &sem) const {
    sem.acquire();
    std::thread::id this_thread_id = std::this_thread::get_id();
    std::ostringstream oss;
    oss << this_thread_id;
    std::string thread_name = oss.str();
    {
        std::unique_lock<std::mutex> lock(m);
        std::cout << "Car " << ID << " acquired parking space " << thread_name << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds((1)));
    {
        std::unique_lock<std::mutex> lock(m);
        std::cout << "Car " << ID << " left parking space " << thread_name << std::endl;

    }

    sem.release();
}

void Car::Print() const {
    std::cout << "ID: " << ID
    << "\nName: " << name
    << "\nNumber: " << number << std::endl;
}
