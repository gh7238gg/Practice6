#include <iostream>
#include <string>
#include <chrono>
#include <thread>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

/// <summary>
/// Состояния цветов светофора
/// </summary>
enum TrafficLightsState
{
    RED, YELLOW, GREEN
};

/// <summary>
/// Адрес, где установлен светофор
/// </summary>
struct Address
{
    string country;   // страна
    string city;      // город
    string street;    // улица
    double latitude;  // широта
    double longitude; // долгота
};

class TrafficLight
{
private:
    Address address;

    // Цветной вывод через ANSI-коды (работает в консоли Windows 10+)
    static string ColoredCircle(TrafficLightsState state)
    {
        switch (state)
        {
        case RED:    return "\033[31m\xE2\x97\x8F КРАСНЫЙ\033[0m";
        case YELLOW: return "\033[33m\xE2\x97\x8F ЖЁЛТЫЙ\033[0m";
        case GREEN:  return "\033[32m\xE2\x97\x8F ЗЕЛЁНЫЙ\033[0m";
        }
        return "";
    }

public:
    TrafficLight(Address addr)
    {
        address = addr;
    }

    /// <summary>
    /// Возвращает состояние светофора по секундам текущей минуты:
    /// 0-5 жёлтый, 6-35 красный, 36-59 зелёный
    /// </summary>
    TrafficLightsState GetCurrentState() const
    {
        // Фиксируем время
        auto now = chrono::system_clock::now();
        // Приводим до секунд
        auto nowSec = chrono::duration_cast<chrono::seconds>(now.time_since_epoch());
        // Остаток от деления - секунды текущей минуты
        int seconds = static_cast<int>(nowSec.count() % 60);

        if (seconds >= 0 && seconds <= 5)
        {
            return YELLOW;
        }
        else if (seconds >= 6 && seconds <= 35)
        {
            return RED;
        }
        else
        {
            return GREEN;
        }
    }

    /// <summary>
    /// Печатает в консоль адрес светофора и его текущий свет
    /// </summary>
    void GetInfo() const
    {
        cout << "----------------------------------------" << endl;
        cout << "Светофор" << endl;
        cout << "Адрес: " << address.country << ", " << address.city
            << ", " << address.street << endl;
        cout << "Координаты: " << address.latitude << ", " << address.longitude << endl;
        cout << "Сейчас горит: " << ColoredCircle(GetCurrentState()) << endl;
        cout << "----------------------------------------" << endl;
    }
};

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); // русский текст в консоли

    // Включаем поддержку цветных ANSI-кодов
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(console, &mode))
    {
        SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif

    // Тестовые данные: светофор на Тверской улице в Москве
    // (координаты примерные, можно заменить на любой светофор с карты)
    Address address;
    address.country = "Россия";
    address.city = "Москва";
    address.street = "Тверская улица";
    address.latitude = 55.7570;
    address.longitude = 37.6150;

    TrafficLight light(address);

    while (true)
    {
        light.GetInfo();
        this_thread::sleep_for(chrono::milliseconds(23000));
    }

    return 0;
}
