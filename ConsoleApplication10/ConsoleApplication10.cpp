#include <iostream>
#include <cstring>
#include <cassert>
#pragma warning(disable:4996)

using namespace std;

class Airplane {
private:
    int _id;
    char* _model;
    char* _color;
    double _engine;
    int _capacity;

public:
    static int staticId;
    static int MAXCOUNT;

    Airplane()
        : _id(++staticId), _model(nullptr), _color(nullptr),
        _engine(0), _capacity(0) {
    }

    explicit Airplane(const char* model,
        const char* color,
        double engine,
        int capacity)
        : _id(++staticId), _engine(engine), _capacity(capacity) {

        assert(model != nullptr);
        assert(color != nullptr);
        assert(engine > 0);
        assert(capacity > 0);

        _model = new char[strlen(model) + 1];
        strcpy(_model, model);

        _color = new char[strlen(color) + 1];
        strcpy(_color, color);
    }

    int getId() const {
        return _id;
    }

    const char* getModel() const {
        return _model;
    }

    const char* getColor() const {
        return _color;
    }

    double getEngine() const {
        return _engine;
    }

    int getCapacity() const {
        return _capacity;
    }

    void setModel(const char* model) {
        assert(model != nullptr);

        delete[] _model;

        _model = new char[strlen(model) + 1];
        strcpy(_model, model);
    }

    void setColor(const char* color) {
        assert(color != nullptr);

        delete[] _color;

        _color = new char[strlen(color) + 1];
        strcpy(_color, color);
    }

    void setEngine(double engine) {
        assert(engine > 0);
        _engine = engine;
    }

    void setCapacity(int capacity) {
        assert(capacity > 0);
        _capacity = capacity;
    }

    void print() const {
        cout << "Id: " << _id << endl;
        cout << "Model: " << _model << endl;
        cout << "Color: " << _color << endl;
        cout << "Engine: " << _engine << endl;
        cout << "Capacity: " << _capacity << endl;
        cout << "------------------------" << endl;
    }

    ~Airplane() {
        delete[] _model;
        delete[] _color;
    }
};

int Airplane::staticId = 0;
int Airplane::MAXCOUNT = 100;


class Garage {
private:
    Airplane** airplanes;
    size_t _count;
    char* _name;
    char* _address;

public:

    Garage(const char* name, const char* address)
        : airplanes(nullptr), _count(0),
        _name(nullptr), _address(nullptr) {

        assert(name != nullptr);
        assert(address != nullptr);

        _name = new char[strlen(name) + 1];
        strcpy(_name, name);

        _address = new char[strlen(address) + 1];
        strcpy(_address, address);
    }

    void addAirplane(Airplane* airplane) {

        assert(airplane != nullptr);

        if (_count >= Airplane::MAXCOUNT) {
            cout << "Limit dolub!" << endl;
            return;
        }

        Airplane** temp = new Airplane * [_count + 1];

        for (size_t i = 0; i < _count; i++) {
            temp[i] = airplanes[i];
        }

        temp[_count] = airplane;

        delete[] airplanes;

        airplanes = temp;

        _count++;
    }

    Airplane* getAirplaneById(int id) {

        for (size_t i = 0; i < _count; i++) {

            if (airplanes[i]->getId() == id) {
                return airplanes[i];
            }
        }

        return nullptr;
    }

    Airplane** getAirplanesCapacityGreaterThan(int capacity) {

        int count = 0;

        for (size_t i = 0; i < _count; i++) {

            if (airplanes[i]->getCapacity() > capacity) {
                count++;
            }
        }

        if (count == 0) {
            return nullptr;
        }

        Airplane** result = new Airplane * [count];

        int index = 0;

        for (size_t i = 0; i < _count; i++) {

            if (airplanes[i]->getCapacity() > capacity) {
                result[index++] = airplanes[i];
            }
        }

        return result;
    }

    Airplane** getAirplanesByColor(const char* color) {

        assert(color != nullptr);

        int count = 0;

        for (size_t i = 0; i < _count; i++) {

            if (strcmp(airplanes[i]->getColor(), color) == 0) {
                count++;
            }
        }

        if (count == 0) {
            return nullptr;
        }

        Airplane** result = new Airplane * [count];

        int index = 0;

        for (size_t i = 0; i < _count; i++) {

            if (strcmp(airplanes[i]->getColor(), color) == 0) {
                result[index++] = airplanes[i];
            }
        }

        return result;
    }

    void print() const {

        cout << "Garage: " << _name << endl;
        cout << "Address: " << _address << endl;
        cout << "Count: " << _count << endl;

        cout << "==========================" << endl;

        for (size_t i = 0; i < _count; i++) {
            airplanes[i]->print();
        }
    }

    ~Garage() {

        for (size_t i = 0; i < _count; i++) {
            delete airplanes[i];
        }

        delete[] airplanes;
        delete[] _name;
        delete[] _address;
    }
};


int main() {

    Garage garage("Sky Garage", "Baku");

    Airplane* a1 = new Airplane("Boeing 747", "White", 4.5, 350);
    Airplane* a2 = new Airplane("Airbus A320", "Blue", 3.8, 220);
    Airplane* a3 = new Airplane("F16", "Gray", 6.1, 2);

    garage.addAirplane(a1);
    garage.addAirplane(a2);
    garage.addAirplane(a3);

    garage.print();

    cout << endl;

    Airplane* found = garage.getAirplaneById(2);

    if (found != nullptr) {
        cout << "Tapilan Airplane:" << endl;
        found->print();
    }
    else {
        cout << "Tapilmadi" << endl;
    }

    return 0;
}