#include <iostream>
using namespace std;

enum TransmissionType
{
    MANUAL_5_GEAR,
    MANUAL_6_GEAR,
    AUTOMATIC_FWD,
    AUTOMATIC_RWD
};

class Car
{
public:
    string brand;
    string model;
    string series;
    string color;
    TransmissionType transmission_type;

    // Constructor
    /*
        Constructor adalah fungsi yang wajib ada
        di setiap class
    */
    Car(string i_brand, string i_model, string i_series, string i_color, TransmissionType i_transmission_type)
    {
        brand = i_brand;
        model = i_model;
        series = i_series;
        color = i_color;
        transmission_type = i_transmission_type;
    }

    void printInfo()
    {
        cout << "Brand : " << brand << endl;
        cout << "Model : " << model << endl;
        cout << "Series: " << series << endl;
        cout << "Color : " << color << endl;
        cout << "Trans : ";

        switch (transmission_type)
        {
        case MANUAL_5_GEAR:
            cout << "Manual 5 Gear" << endl;
            break;

        case MANUAL_6_GEAR:
            cout << "Manual 6 Gear" << endl;
            break;

        case AUTOMATIC_FWD:
            cout << "Automatic Front Wheel Drive" << endl;
            break;

        case AUTOMATIC_RWD:
            cout << "Automatic Rear Wheel Drive" << endl;
            break;
        }
    }
};

int main()
{
    Car mobil_geo = Car("Toyota", "Supra", "RX", "Blue", MANUAL_5_GEAR);
    Car mobil_dhonan = Car("Honda", "Civic", "2026", "Ice White", AUTOMATIC_FWD);

    mobil_geo.printInfo();
    mobil_dhonan.printInfo();

    return 0;
}