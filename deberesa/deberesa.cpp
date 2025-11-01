#include <iostream>
#include <string>
#include <vector>
using namespace std;

//shablon dla infi
template<typename T>
string getTypeName() {
    if (is_same<T, int>::value) return "int";
    if (is_same<T, double>::value) return "double";
    if (is_same<T, char>::value) return "char";
    if (is_same<T, bool>::value) return "bool";
    if (is_same<T, float>::value) return "float";
    if (is_same<T, string>::value) return "string";
    if (is_same<T, long>::value) return "long";
    if (is_same<T, short>::value) return "short";
    return "unknown type";
}

//print informasion
template<typename T>
void printTypeInfo(const T& value) {
    cout << "TIP: " << getTypeName<T>()
        << ", znachena: " << value
        << ", rozmir: " << sizeof(T) << " bait" << endl;
}

// specializm dla vector
template<typename T>
void printTypeInfo(const vector<T>& vec) {
    cout << "TIP: vector<" << getTypeName<T>() << ">"
        << ", RAZMER: " << vec.size()
        << ", EMKAST: " << vec.capacity()
        << ", RAZMER ELEMENT: " << sizeof(T) << " BAit" << endl;

    cout << "ELEMENT: ";
    for (const auto& element : vec) {
        cout << element << " ";
    }
    cout << endl;
}


//cheslo v simvol dla reinterpret_cast
void numberToCharReinterpret(int number) {

    // reinterpret_cast peretvorue int* в char*
    char* charPtr = reinterpret_cast<char*>(&number);

    cout << *charPtr << "'" << endl;
    cout << "ASCII: " << static_cast<int>(*charPtr) << endl;

    //skolko baitov
    cout << "BAITS NUM " << number;
    for (size_t i = 0; i < sizeof(int); i++) {
        cout << "[" << i << "]: '" << charPtr[i] << "' ";
    }
    cout << endl;
}

//dla staticcast
void numberToCharStatic(int number) {
    cout << "vhidne num: " << number << endl;

    // staticcast peretvorena int в char
    char character = static_cast<char>(number);

    cout << "num(,./): '" << character << "'" << endl;
    cout << "ASCII : " << static_cast<int>(character) << endl;
}

//vector to num 
string vectorToString(const vector<int>& numbers) {
    string result;
    for (int num : numbers) {
        result += static_cast<char>(num);
    }
    return result;
}

// demostrasion
void demonstrateTypes() {
    cout << "demostrasion" << endl;

    int intValue = 42;
    double doubleValue = 3.14159;
    char charValue = 'X';
    bool boolValue = true;
    float floatValue = 2.718f;
    string stringValue = "Hello World";
    long longValue = 123456789L;

    printTypeInfo(intValue);
    printTypeInfo(doubleValue);
    printTypeInfo(charValue);
    printTypeInfo(boolValue);
    printTypeInfo(floatValue);
    printTypeInfo(stringValue);
    printTypeInfo(longValue);
}


void demonstrateVectors() {
    cout << "\ndemostrasion VECTOR " << endl;

    vector<int> intVector = { 1, 2, 3, 4, 5 };
    vector<double> doubleVector = { 1.1, 2.2, 3.3 };
    vector<char> charVector = { 'a', 'b', 'c' };
    vector<string> stringVector = { "one", "two", "three" };

    printTypeInfo(intVector);
    printTypeInfo(doubleVector);
    printTypeInfo(charVector);
    printTypeInfo(stringVector);
}


void demonstrateNumberConversion() {
    cout << "\ndemonstracia NUMs" << endl;

    vector<int> testNumbers = { 65, 97, 48, 32, 126, 256, 1000 };

    for (int num : testNumbers) {
        numberToCharReinterpret(num);
        numberToCharStatic(num);
        cout << "---" << endl;
    }

    vector<int> asciiCodes = { 72, 101, 108, 108, 111, 32, 87, 111, 114, 108, 100 };
    string result = vectorToString(asciiCodes);
    cout << "vector ASCII kodiv: \"" << result << "\"" << endl;
}

int main() {
    int choice;

    do {
       
        cout << "1. demostrasion" << endl;
        cout << "2. demostrasion vector" << endl;
        cout << "3. demostrasion NUms" << endl;
        cout << "4. test yuor num" << endl;
        cout << "5. salir" << endl;
        cin >> choice;

        switch (choice) {
        case 1:
            demonstrateTypes();
            break;

        case 2:
            demonstrateVectors();
            break;

        case 3:
            demonstrateNumberConversion();
            break;

        case 4: {
            int userNumber;
            cout << "print num: ";
            cin >> userNumber;
            numberToCharReinterpret(userNumber);
            numberToCharStatic(userNumber);
            break;
        }

        case 5:
            cout << "chao" << endl;
            break;

        default:
            cout << "MUI MAL" << endl;
            break;
        }

    } while (choice != 5);

    return 0;
}