// class_work_friends_methods.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>

using namespace std;

// Enum for water body type
enum WaterType {
    LAKE,
    SEA,
    RIVER,
    OCEAN
};

class Reservoir {
private:
    string name;
    WaterType type;
    double width;
    double length;
    double maxDepth;

    static int count;

public:

    // Default constructor
    Reservoir() {
        name = "Unknown";
        type = LAKE;
        width = 0;
        length = 0;
        maxDepth = 0;

        count++;
    }

    // Constructor with parameters
    Reservoir(string n, WaterType t,
        double w, double l, double d) {

        name = n;
        type = t;
        width = w;
        length = l;
        maxDepth = d;

        count++;
    }

    // Destructor
    ~Reservoir() {
        count--;
    }

    // Getters
    string getName() const {
        return name;
    }

    WaterType getType() const {
        return type;
    }

    double getWidth() const {
        return width;
    }

    double getLength() const {
        return length;
    }

    double getMaxDepth() const {
        return maxDepth;
    }

    // Setters
    void setName(string n) {
        name = n;
    }

    void setType(WaterType t) {
        type = t;
    }

    void setWidth(double w) {
        width = w;
    }

    void setLength(double l) {
        length = l;
    }

    void setMaxDepth(double d) {
        maxDepth = d;
    }

    // Surface area
    double getSurfaceArea() const {
        return width * length;
    }

    // Approximate volume
    double getVolume() const {
        return width * length * maxDepth;
    }

    // Static method
    // Check if same type
    static bool sameType(const Reservoir& r1,
        const Reservoir& r2) {

        return r1.type == r2.type;
    }

    // Static method
    // Compare surface area
    static int compareArea(const Reservoir& r1,
        const Reservoir& r2) {

        double area1 = r1.getSurfaceArea();
        double area2 = r2.getSurfaceArea();

        if (area1 > area2)
            return 1;

        if (area1 < area2)
            return -1;

        return 0;
    }

    // Get object count
    static int getCount() {
        return count;
    }

    // Prefix ++
    Reservoir& operator++() {

        width++;
        length++;
        maxDepth++;

        return *this;
    }

    // Postfix ++
    Reservoir operator++(int) {

        Reservoir temp = *this;

        width++;
        length++;
        maxDepth++;

        return temp;
    }

    // Friend operators
    friend ostream& operator<<(ostream& out,
        const Reservoir& r);

    friend istream& operator>>(istream& in,
        Reservoir& r);

    friend bool operator==(const Reservoir& r1,
        const Reservoir& r2);

    friend bool operator!=(const Reservoir& r1,
        const Reservoir& r2);
};

// Static field initialization
int Reservoir::count = 0;

// Output operator
ostream& operator<<(ostream& out,
    const Reservoir& r) {

    out << "Name: " << r.name << endl;

    out << "Type: ";

    switch (r.type) {
    case LAKE:
        out << "Lake";
        break;

    case SEA:
        out << "Sea";
        break;

    case RIVER:
        out << "River";
        break;

    case OCEAN:
        out << "Ocean";
        break;
    }

    out << endl;

    out << "Width: " << r.width << endl;
    out << "Length: " << r.length << endl;
    out << "Max depth: " << r.maxDepth << endl;

    return out;
}

// Input operator
istream& operator>>(istream& in,
    Reservoir& r) {

    int typeInput;

    cout << "Enter name: ";
    in >> r.name;

    cout << "Choose type:\n";
    cout << "0 - Lake\n";
    cout << "1 - Sea\n";
    cout << "2 - River\n";
    cout << "3 - Ocean\n";

    in >> typeInput;

    r.type = static_cast<WaterType>(typeInput);

    cout << "Enter width: ";
    in >> r.width;

    cout << "Enter length: ";
    in >> r.length;

    cout << "Enter max depth: ";
    in >> r.maxDepth;

    return in;
}

// ==
bool operator==(const Reservoir& r1,
    const Reservoir& r2) {

    return r1.name == r2.name &&
        r1.type == r2.type &&
        r1.width == r2.width &&
        r1.length == r2.length &&
        r1.maxDepth == r2.maxDepth;
}

// !=
bool operator!=(const Reservoir& r1,
    const Reservoir& r2) {

    return !(r1 == r2);
}

// MAIN
int main() {

    Reservoir r1("BlackSea", SEA,
        1000, 2000, 500);

    Reservoir r2("LakeBlue", LAKE,
        500, 700, 100);

    cout << "Reservoir 1:\n";
    cout << r1 << endl;

    cout << "Reservoir 2:\n";
    cout << r2 << endl;

    // Volume
    cout << "Volume of r1: "
        << r1.getVolume() << endl;

    // Surface area
    cout << "Surface area of r2: "
        << r2.getSurfaceArea() << endl;

    // Same type
    if (Reservoir::sameType(r1, r2))
        cout << "Same type\n";
    else
        cout << "Different types\n";

    // Compare area
    int result =
        Reservoir::compareArea(r1, r2);

    if (result == 1)
        cout << "r1 has larger area\n";

    else if (result == -1)
        cout << "r1 has smaller area\n";

    else
        cout << "Areas are equal\n";

    // ==
    if (r1 == r2)
        cout << "Objects are equal\n";
    else
        cout << "Objects are different\n";

    // Prefix ++
    ++r1;

    cout << "\nAfter ++r1:\n";
    cout << r1 << endl;

    // Postfix ++
    r2++;

    cout << "After r2++:\n";
    cout << r2 << endl;

    // Object count
    cout << "Object count: "
        << Reservoir::getCount()
        << endl;

    return 0;
}