#include <iostream>
using namespace std;
#include <fstream>
#include <bitset>
#include <string>

class Reservoir {
private:
    string name;
    string type;
    int width;
    int length;
    int depth;
public:
    //конструктори
    Reservoir() {
        name = "x";
        type = "x";
        width = 0;
        length = 0;
        depth = 0;
    }

    Reservoir(string n, string t, int w, int l, int d) { //конструктор з параметрами
        name = n;
        type = t;
        width = w;
        length = l;
        depth = d;
    }

    explicit Reservoir(const Reservoir& other) { //конструктор копіювання
        name = other.name;
        type = other.type;
        width = other.width;
        length = other.length;
        depth = other.depth;
    }

    //сеттери
    void setName(string n) {
        name = n;
    };
    void setType(string t) {
        type = t;
    };
    void setWidth(int w) {
        width = w;
    };
    void setLength(int l) {
        length = l;
    };
    void setDepth(int d) {
        depth = d;
    };

    //геттери
    string getName() const {
        return name;
    };
    string getType() const {
        return type;
    };
    int getWidth() const {
        return width;
    };
    int getLength() const {
        return length;
    };
    int getDepth() const {
        return depth;
    };


    //інші методи
    int getVolume() const { //визначеня обсягу
        int v; 
        v = width * length * depth;
        return v;
    }
    int getArea() const { //визначеня площі
        int a;
        a = width * length;
        return a;
    };
    bool isSameType(const Reservoir& other) const { //порівняня типів
        return this->type == other.type;
    }
    bool hasLargerSurfaceThan(const Reservoir& other) const { //порівнняня розмірів водоїми одного типу
        if (this->type != other.type) {
            return false;
        }
        int thisArea = this->width * this->length;
        int otherArea = other.width * other.length;
        return thisArea > otherArea;
    }

    void printout() {
        cout << "Name: " << name << endl;
        cout << "Type: " << type << endl;
        cout << "Width: " << width << endl;
        cout << "Length: " << length << endl;
        cout << "Depth: " << depth << endl;
        cout << "Volume: " << getVolume() << endl;
        cout << "Area: " << getArea() << endl;
        cout << endl;
    }
};

string stringToBinary(const std::string& input) {
    string binaryResult;
    for (char c : input) {
        bitset<8> bits(c); // Convert character to 8-bit binary
        binaryResult += bits.to_string();
    }
    return binaryResult;
}

int main()
{
    //Reservoir GreatLake("Great Lake", "lake", 20, 40, 20);
    //Reservoir SmallLake("Small Lake", "lake", 5, 7, 3);
    //Reservoir GreatRiver(GreatLake);
    //GreatRiver.setName("Great River");
    //GreatRiver.setLength(2000);
    //GreatRiver.printout();
    int size;
    int counter = 0;
    cout << "Enter size of array: ";
    cin >> size;
    Reservoir* arr = new Reservoir[size];
    cout << "-------------------------------------------------------------------------------------------------------------------" << endl;
    cout << "constructors: input 1 for noparam constructor, 2 for param constructor, 3 to delete a selected class from the array" << endl;
    cout << "prints: 4 to print out all classes, 5 to print out only a selected class" << endl;
    cout << "saving: 6 to save to a dedicated binary file" << endl;
    cout << "other: 7 to set a selected value of a selected class" << endl;
    cout << "-------------------------------------------------------------------------------------------------------------------" << endl;

    while (true) { //constructor bez parametriv
        int x = 0;
        cin >> x;
        if (x == 1) {
            arr[counter] = Reservoir();
            cout << "created class on index: " << counter + 1 << endl;
            int counter =+ 1;
        }
        if (x == 2) { //constructor parametriv
            string n;
            string t;
            int w;
            int l;
            int d;
            cout << "input name: ";
            cin >> n;
            cout << "input type: ";
            cin >> t;
            cout << "input width: ";
            cin >> w;
            cout << "input length: ";
            cin >> l;
            cout << "input depth: ";
            cin >> d;
            arr[counter] = Reservoir(n, t, w, l, d);
            cout << "created class on index: " << counter + 1 << endl;
            counter = +1;
        }
        if (x == 3) { //псевдов видаленя
            int i = 0;
            cout << "enter index of what class to delete: ";
            cin >> i;
            arr[i - 1] = Reservoir();
            cout << "deleted." << endl;
        }
        if (x == 4) { //вивід інфи про кожний класс у ерреї
            for (int i = 0; i < size; i++) {
                arr[i].printout();
            }
        }
        if (x == 5) { //вивід інфи про вибраний класс у ерреї
            int i = 0;
            cout << "enter index of what class to printout: ";
            cin >> i;
            arr[i-1].printout();
        }
        if (x == 6) { //робе новий стрінг потім додає до неї стрінги інформаціі конвертовані в бінарність функцію яку я вкрав в чатагпт (це єдине що я сам не написав)
            int i = 0;
            cout << "enter index of what class to convert to binary in a file: ";
            cin >> i;

            string binaryData = "";
            binaryData += stringToBinary("Name: " + arr[i - 1].getName()) + "\n";
            binaryData += stringToBinary("Type: " + arr[i - 1].getType()) + "\n";
            binaryData += stringToBinary("Width: " + to_string(arr[i - 1].getWidth())) + "\n";
            binaryData += stringToBinary("Length: " + to_string(arr[i - 1].getLength())) + "\n";
            binaryData += stringToBinary("Depth: " + to_string(arr[i - 1].getDepth())) + "\n";

            ofstream file("binary.txt");
            file << binaryData;
            file.close();

            cout << "File 'binary.txt' created with binary data." << endl;
        }
        if (x == 7) { //зміна одної зміної за допомогою сеттерів
            int index = 0;
            cout << "enter index of what class to change: ";
            cin >> index;

            char field;
            cout << "enter what value to change: (n, t, w, l, d): ";
            cin >> field;

            if (field == 'n') {
                string x;
                cout << "enter new variable (string): ";
                cin >> x;
                arr[index - 1].setName(x);
            }
            if (field == 't') {
                string x;
                cout << "enter new variable (string): ";
                cin >> x;
                arr[index - 1].setType(x);
            }
            if (field == 'w') {
                int x;
                cout << "enter new variable (int): ";
                cin >> x;
                arr[index - 1].setWidth(x);
            }
            if (field == 'l') {
                int x;
                cout << "enter new variable (int): ";
                cin >> x;
                arr[index - 1].setLength(x);
            }
            if (field == 'd') {
                int x;
                cout << "enter new variable (int): ";
                cin >> x;
                arr[index - 1].setDepth(x);
            }
        }

    }
    delete[] arr;
}