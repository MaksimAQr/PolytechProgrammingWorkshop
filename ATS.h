#ifndef ATS_H
#define ATS_H
#include <string>
#include <regex>
#include <sstream>


class ATS {
public:
    [[nodiscard]] std::string getAddress() const;
    [[nodiscard]] std::uint32_t getConsumersCount() const;
    double getMonthlyFee();

    ATS()
    {
        initializeDefault();
    }

    ATS(const std::string &address) {
        this->address = address;
    }

    void setMonthlyFee(double fee);
    double calculateTotalRevenue() const;
    void addConsumer();
    void removeConsumer();
    void displayData();

    static bool isFractionalNumber(const std::string& number) {
        const std::regex pattern(R"(^[+-]?(\d+\.?\d*|\.\d+)([eE][+-]?\d+)?$)");
        bool isNumber = std::regex_match(number, pattern);
        if (number.length() - number.find(number) > 9) {
            return false;
        }
        return isNumber;
    }

    static bool IsNumber(std::string some_string) {

        const std::regex pattern(R"(^[+-]?([1-9]\d+))");
        bool isNumber = std::regex_match(some_string, pattern);
        return (isNumber || some_string == "0");

    }


    void inputFromConsole() {
        std::cout << "Введите адрес АТС: ";
        std::getline(std::cin, address);

        std::cout << "Введите количество абонентов: ";
        std::string consumers;
        while (true) {
            while (std::cin >> consumers && !ATS::IsNumber(consumers)) {
                std::cout << "Ошибка! Введите число: ";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            if (std::stod(consumers) < 0) {
                std::cout << "Ошибка! Введите положительное число: ";
                continue;
            }
            if (std::stod(consumers) > 1e9) {
                std::cout << "Ошибка! Слишком большое число: ";
                continue;
            }
            this->consumersCount = std::stoul(consumers);
            break;
        }

        std::string fee;
        std::cout << "Введите абонентскую плату: ";
        while (std::cin >> fee && !ATS::isFractionalNumber(fee)) {
            std::cout << "Ошибка! Введите дробное число: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        this->setMonthlyFee(std::stod(fee));
        std::cin.ignore();
    }

private:
    std::string address;
    std::uint32_t consumersCount;
    double monthlyFee;

    void initializeDefault() {
        this->address = "";
        this->consumersCount = 0;
        ATS::monthlyFee = 0;

    }
};

#endif //ATS_H
