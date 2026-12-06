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
};

int main()
{
    Car mobil_geo = Car("Daihatsu", "Feroza", "G", "Blue", MANUAL_5_GEAR);

    cout << mobil_geo.brand << endl;
    cout << mobil_geo.model << endl;
    cout << mobil_geo.series << endl;
    cout << mobil_geo.color << endl;

    switch (mobil_geo.transmission_type)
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

    return 0;
}