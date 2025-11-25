#pragma hdrstop
#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

//WashingMachine.h

enum class MachineState { OFF, ON };
enum class WashMode { WASH, QUICK_WASH, SPIN };
enum class MotorState { OFF, ON };
enum class PumpState { OFF, FILL, DRAIN };

class WashingMachine {
private:
    MachineState power;
    WashMode mode;
    int rpm;
    int waterLevel;
    MotorState motor;
    PumpState pump;

    void updateRpm();

public:
    //Конструктор за замовчуванням
    WashingMachine();

    //Конструктор з параметром
    WashingMachine(WashMode initMode, int initWaterLevel);

    //Конструктор копіювання
    WashingMachine(const WashingMachine& other);

    //Деструктор
    ~WashingMachine();

    void TurnOn();
    void TurnOff();
    void SelectMode(WashMode m);
    void StartWaterLevel(int target);
    void FinishWaterLevel(int target);
    void StartWork();
    void Stop();

    void ShowState();
    void SaveStateToFile();

    int GetWaterLevel() const { return waterLevel; }
};

//WashingMachine.cpp
void WashingMachine::updateRpm() {
    switch(mode) {
        case WashMode::WASH:       rpm = 400; break;
        case WashMode::QUICK_WASH: rpm = 600; break;
        case WashMode::SPIN:       rpm = 1000; break;
    }
}

//Конструктор за замовчуванням
WashingMachine::WashingMachine() {
    cout << "[Constructor] Виклик конструктора за замовчуванням." << endl;
    power = MachineState::OFF;
    mode = WashMode::WASH;
    rpm = 400;
    waterLevel = 0;
    motor = MotorState::OFF;
    pump = PumpState::OFF;
}

//Конструктор ініціалізації
WashingMachine::WashingMachine(WashMode initMode, int initWaterLevel) {
    cout << "[Constructor] Виклик конструктора ініціалізації." << endl;
    power = MachineState::ON;
    mode = initMode;

    if (initWaterLevel < 0) waterLevel = 0;
    else if (initWaterLevel > 40) waterLevel = 40;
    else waterLevel = initWaterLevel;

    updateRpm();
    motor = MotorState::OFF;
    pump = PumpState::OFF;
}

//Конструктор копіювання
WashingMachine::WashingMachine(const WashingMachine& other) {
    cout << "[Constructor] Виклик конструктора копіювання." << endl;
    this->power = other.power;
    this->mode = other.mode;
    this->rpm = other.rpm;
    this->waterLevel = other.waterLevel;
    this->motor = other.motor;
    this->pump = other.pump;
}

// Деструктор
WashingMachine::~WashingMachine() {
    // cout << "[Destructor] Об'єкт знищено." << endl;
}
void WashingMachine::TurnOn() {
    power = MachineState::ON;
    mode = WashMode::WASH;
    updateRpm();
}

void WashingMachine::TurnOff() {
    motor = MotorState::OFF;
    pump = PumpState::OFF;
    power = MachineState::OFF;
}

void WashingMachine::SelectMode(WashMode m) {
    if (power == MachineState::ON) {
        mode = m;
        updateRpm();
    }
}

void WashingMachine::StartWaterLevel(int target) {
    if (power == MachineState::ON && target >= 0 && target <= 40) {
        if (target > waterLevel) pump = PumpState::FILL;
        else if (target < waterLevel) pump = PumpState::DRAIN;
    }
}

void WashingMachine::FinishWaterLevel(int target) {
    if (pump != PumpState::OFF) {
        waterLevel = target;
        pump = PumpState::OFF;
    }
}

void WashingMachine::StartWork() {
    if (power == MachineState::OFF) return;

    if (mode == WashMode::SPIN) {
        pump = PumpState::DRAIN;
        motor = MotorState::OFF;
    } else {
        motor = MotorState::ON;
        bool normal = (waterLevel >= 10 && waterLevel <= 30);
        if (!normal)
            pump = (waterLevel < 10) ? PumpState::FILL : PumpState::DRAIN;
        else
            pump = PumpState::OFF;
    }
}

void WashingMachine::Stop() {
    if (mode == WashMode::WASH || mode == WashMode::QUICK_WASH)
        waterLevel = 30;
    else
        waterLevel = 0;
    motor = MotorState::OFF;
    pump = PumpState::OFF;
}

void WashingMachine::ShowState() {
    cout << " | Стан: " << (power == MachineState::ON ? "УВІМК" : "ВИМК")
         << " | Режим: " << (mode == WashMode::WASH ? "Прання" :
                              mode == WashMode::QUICK_WASH ? "Швидке" : "Віджим")
         << " | Вода: " << waterLevel << " л"
         << " | Двигун: " << (motor == MotorState::ON ? "ON" : "OFF")
         << endl;
    SaveStateToFile();
}

void WashingMachine::SaveStateToFile() {
    ofstream f("output.txt", ios::app);
    if (f.is_open()) {
         f << "Стан: " << (power == MachineState::ON ? "УВІМК" : "ВИМК")
         << " | Режим: " << (mode == WashMode::WASH ? "Прання" :
                              mode == WashMode::QUICK_WASH ? "Швидке" : "Віджим")
         << " | Вода: " << waterLevel << " л" << endl;
         f.close();
    }
}

//main.cpp

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    //Тестування конструктора за замовчуванням
    cout << "--- Тест 1: Конструктор за замовчуванням ---" << endl;
    WashingMachine machineDefault;
    cout << "Об'єкт створено. Стан:" << endl;
    machineDefault.ShowState();
    cout << endl;

    //Тестування конструктора ініціалізації
    cout << "--- Тест 2: Конструктор ініціалізації ---" << endl;
    cout << "Створюємо машину: Режим=Швидке прання, Вода=25л" << endl;
    WashingMachine machineInit(WashMode::QUICK_WASH, 25);
    cout << "Об'єкт створено. Стан:" << endl;
    machineInit.ShowState();
    cout << endl;

    //Тестування конструктора копіювання
    cout << "--- Тест 3: Конструктор копіювання ---" << endl;
    cout << "Створюємо копію попередньої машини (machineInit)" << endl;
    WashingMachine machineCopy(machineInit);
    cout << "Об'єкт створено. Стан:" << endl;
    machineCopy.ShowState();

    //Перевірка незалежності копії
    cout << "Змінюємо оригінал (зливаємо воду до 0)..." << endl;
    machineInit.TurnOn();
    machineInit.FinishWaterLevel(0);

    cout << "Оригінал (machineInit): ";
    machineInit.ShowState();

    cout << "Копія (machineCopy):    ";
    machineCopy.ShowState();

    if (machineCopy.GetWaterLevel() == 25) {
        cout << ">>Копія залишилася незмінною (глибоке копіювання працює)." << endl;
    }
    cout << endl;

    cout << "=== ЗАВЕРШЕННЯ ТЕСТУВАННЯ ===" << endl;

    cout << "Натисніть Enter для виходу...";
    cin.get();
    return 0;
}
