#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

class Address
{
private:
    std::string city;
    std::string street;
    int houseNumber;
    int apartmentNumber;

public:
    Address(const std::string& city, const std::string& street, int houseNumber, int apartmentNumber)
        : city(city), street(street), houseNumber(houseNumber), apartmentNumber(apartmentNumber) {}

    std::string get_output_address() const 
    {
        return city + ", " + street + ", " + std::to_string(houseNumber) + ", " + std::to_string(apartmentNumber);
    }

    std::string get_city() const 
    {
        return city;
    }
};

void sort_addresses(std::vector<Address>& addresses)
{
    std::sort(addresses.begin(), addresses.end(), [](const Address& a, const Address& b)
        {
            return a.get_city() < b.get_city();
        });
}

int main()
{
    std::ifstream inputFile("in.txt");
    std::ofstream outputFile("out.txt");

    if (!inputFile.is_open() || !outputFile.is_open())
    {
        std::cerr << "Ошибка при открытии файлов." << std::endl;
        return 1;
    }

    int N;
    inputFile >> N;
    inputFile.ignore();

    std::vector<Address> addresses;

    for (int i = 0; i < N; ++i)
    {
        std::string city;
        std::string street;
        int houseNumber;
        int apartmentNumber;

        std::getline(inputFile, city);
        std::getline(inputFile, street);
        inputFile >> houseNumber;
        inputFile >> apartmentNumber;
        inputFile.ignore();
        
        addresses.emplace_back(city, street, houseNumber, apartmentNumber);
    }
    
    sort_addresses(addresses);
    
    outputFile << N << std::endl;
    
    for (const auto& address : addresses)
    {
        outputFile << address.get_output_address() << std::endl;
    }
    
    inputFile.close();
    outputFile.close();

    return 0;
}