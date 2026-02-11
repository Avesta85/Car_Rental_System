#include "../../Include/main_class/Carservice.h"
#include "../../Include/file/FileManager.h"

#include <future>
#include <memory>

CarService::CarService() = default;

CarService::~CarService() = default;

CarService & CarService::getInstance() {
    static CarService* instance = new CarService();
    return *instance;
}

CarSchedule * CarService::getSchedule(const std::string &carID) {
    auto schedPtr = _carId_schedule.find(carID);
    return schedPtr ? *schedPtr : nullptr;
}

const mVector<Car *>& CarService::findByTitle(const std::string &title) const {

    static mVector<Car*> emptyTitleResult;
    auto node = _titleIndex.find(title);
    if (node == _titleIndex.end()) {
        return emptyTitleResult;
    }
    return node->_value;
}

const mVector<Car *>& CarService::findByBrand(const std::string &Brand) const {

    static mVector<Car*> emptyBrandResult;
    auto vec = _brandIndex.find(Brand);
    return vec ? *vec : emptyBrandResult;
}

const mVector<Car *>& CarService::findByType(const std::string &type) const {

    static mVector<Car*> emptyTypeResult;
    auto vec = _typeIndex.find(type);
    return vec ? *vec : emptyTypeResult;
}

mVector<Car *> CarService::findByPrice(double minp, double maxp) {
    auto find_it = _priceIndex.Range_query(minp , maxp);
    mVector<Car *> tmp;
    for (auto& v :find_it) {
        for (auto & ca : v) {
            tmp.push_back(ca);
        }
    }
    return tmp;
}

void CarService::loadCars(mVector<pair<Car* , CarSchedule* >>& cars){

    this->clearALL();

    for ( auto& p : cars) {
        this->addCar(p.first, p.second , false);
    }
}

void CarService::addCar(Car *car, CarSchedule *schedule, bool _isnew) {

    auto add_cars = std::async(std::launch::async, [this, car]() {
        _cars.push_back(car);
        return true;
    });


    auto add_id_index = std::async(std::launch::async, [this, car]() {
        _carIdIndex.insert(car->_id, car);
        return true;
    });


    auto add_schedule = std::async(std::launch::async, [this, car, schedule]() {
        _carId_schedule.insert(car->_id, schedule);
        return true;
    });

    auto add_title = std::async(std::launch::async, [this, car, _isnew]() {
        auto node = _titleIndex.find(car->_title);
        if (node != _titleIndex.end()) {
            node->_value.push_back(car);
        }
        else {
            mVector<Car*> tmp;
            tmp.push_back(car);
            _titleIndex.add(car->_title, tmp);
        }
        return true;
    });


    auto add_brand = std::async(std::launch::async, [this, car]() {
        auto vec = _brandIndex.find(car->_brand);
        if (vec) {
            vec->push_back(car);
        }
        else {
            mVector<Car*> tmp;
            tmp.push_back(car);
            _brandIndex.insert(car->_brand, tmp);
        }
        return true;
    });

    auto add_type = std::async(std::launch::async, [this, car]() {
        auto vec = _typeIndex.find(car->_type);
        if (vec) {
            vec->push_back(car);
        }
        else {
            mVector<Car*> tmp;
            tmp.push_back(car);
            _typeIndex.insert(car->_type, tmp);
        }
        return true;
    });

    auto add_price = std::async(std::launch::async, [this, car]() {
        auto node = _priceIndex.find(car->_price_per_day);
        if (node != _priceIndex.end()) {
            node->_value.push_back(car);
        }
        else {
            mVector<Car*> tmp;
            tmp.push_back(car);
            _priceIndex.add(car->_price_per_day, tmp);
        }
        return true;
    });


    add_cars.get();
    add_id_index.get();
    add_schedule.get();
    add_title.get();
    add_brand.get();
    add_type.get();
    add_price.get();
}

void CarService::removeCar(const std::string &carid) {
    Car* car = findById(carid);
    if (!car) {
        return;
    }

    auto rem_cars = std::async(std::launch::async, [this, car]() {
        auto it = _cars.find(car);
        if (it != _cars.end()) {
            _cars.remove(it);
        }
        return true;
    });


    auto rem_id_index = std::async(std::launch::async, [this, carid]() {
        _carIdIndex.erase(carid);
        return true;
    });


    auto rem_schedule = std::async(std::launch::async, [this, carid]() {
        _carId_schedule.erase(carid);
        return true;
    });


    auto rem_title = std::async(std::launch::async, [this, car]() {
        auto node = _titleIndex.find(car->_title);
        if (node != _titleIndex.end()) {
            auto& vec = node->_value;
            size_t n = vec.size();
            size_t idx = n;
            for (size_t i = 0; i < n; ++i) {
                if (vec[i] == car) {
                    idx = i;
                    break;
                }
            }
            if (idx < n) {
                for (size_t i = idx + 1; i < n; ++i) {
                    vec[i - 1] = vec[i];
                }
                vec.resize(n - 1);
            }
            if (vec.size() == 0) {
                _titleIndex.pop(node);
            }
        }
        return true;
    });


    auto rem_brand = std::async(std::launch::async, [this, car]() {
        auto vec = _brandIndex.find(car->_brand);
        if (vec) {
            size_t n = vec->size();
            size_t idx = n;
            for (size_t i = 0; i < n; ++i) {
                if ((*vec)[i] == car) {
                    idx = i;
                    break;
                }
            }
            if (idx < n) {
                for (size_t i = idx + 1; i < n; ++i) {
                    (*vec)[i - 1] = (*vec)[i];
                }
                vec->resize(n - 1);
            }
            if (vec->size() == 0) {
                _brandIndex.erase(car->_brand);
            }
        }
        return true;
    });


    auto rem_type = std::async(std::launch::async, [this, car]() {
        auto vec = _typeIndex.find(car->_type);
        if (vec) {
            size_t n = vec->size();
            size_t idx = n;
            for (size_t i = 0; i < n; ++i) {
                if ((*vec)[i] == car) {
                    idx = i;
                    break;
                }
            }
            if (idx < n) {
                for (size_t i = idx + 1; i < n; ++i) {
                    (*vec)[i - 1] = (*vec)[i];
                }
                vec->resize(n - 1);
            }
            if (vec->size() == 0) {
                _typeIndex.erase(car->_type);
            }
        }
        return true;
    });


    auto rem_price = std::async(std::launch::async, [this, car]() {
        auto node = _priceIndex.find(car->_price_per_day);
        if (node != _priceIndex.end()) {
            auto& vec = node->_value;
            size_t n = vec.size();
            size_t idx = n;
            for (size_t i = 0; i < n; ++i) {
                if (vec[i] == car) {
                    idx = i;
                    break;
                }
            }
            if (idx < n) {
                for (size_t i = idx + 1; i < n; ++i) {
                    vec[i - 1] = vec[i];
                }
                vec.resize(n - 1);
            }
            if (vec.size() == 0) {
                _priceIndex.pop(node);
            }
        }
        return true;
    });


    rem_cars.get();
    rem_id_index.get();
    rem_schedule.get();
    rem_title.get();
    rem_brand.get();
    rem_type.get();
    rem_price.get();
}

void CarService::saveRequest() {
    // Convenience wrapper so that higher-level code (menus, staff actions, etc.)
    // can force a persistence point without needing direct access to FileManager.
    FileManager::getInstance().SaveFile();
}

void CarService::clearALL() {
    _cars.clear();
    _carIdIndex.clear();
    _carId_schedule.clear();
    _titleIndex.clear();
    _priceIndex.clear();
    _brandIndex.clear();
    _typeIndex.clear();
}

Car * CarService::findById(const std::string &carID)const{

    auto carPtr = _carIdIndex.find(carID);
    return carPtr ? *carPtr : nullptr;
}
