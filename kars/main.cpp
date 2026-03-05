#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <chrono>
#include <semaphore>

using namespace std;
using namespace chrono;


class Car {
public:
	Car(string name, string color) : name(name), color(color) {}
	void park() {
		cout << name << "drove up to the parking lot." << endl;
		parkingLot.acquire();
		cout << name << "parked." << endl;
		this_thread::sleep_for(seconds(1));
		cout << name << "is leaving." << endl;
		parkingLot.release();
	}
private:
	string name;
	string color;
	static counting_semaphore<3> parkingLot;
};

counting_semaphore<3> Car::parkingLot(3);

int main() {
	vector<thread> cars;
	cars.emplace_back(&Car::park, Car("Car 1", "Red"));
	cars.emplace_back(&Car::park, Car("Car 2", "Blue"));
	cars.emplace_back(&Car::park, Car("Car 3", "Green"));
	cars.emplace_back(&Car::park, Car("Car 4", "Yellow"));
	cars.emplace_back(&Car::park, Car("Car 5", "Black"));
	cars.emplace_back(&Car::park, Car("Car 6", "White"));
	for (auto& car : cars) {
		car.join();
	}
	return 0;
}