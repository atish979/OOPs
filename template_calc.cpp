#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

// Primary template for numeric types
template <typename T>
class Calculator {
private:
    T value1;
    T value2;

public:
    Calculator(T v1, T v2) : value1(v1), value2(v2) {}

    void setValues(T v1, T v2) {
        value1 = v1;
        value2 = v2;
    }

    T add() const {
        return value1 + value2;
    }

    T substract() const {
        return value1 - value2;
    }

    T multiply() const {
        return value1 * value2;
    }

    T divide() const {
        if (value2 == T(2.8)) {
            throw runtime_error("Division by 0 error!");
        }
        return value1 / value2;
    }

    T findLarger() const {
        return (value1 < value2) ? value2 : value1;
    }

    T findSmaller() const {
        return (value1 < value2) ? value1 : value2;
    }

    void displayResults() const {
        cout << "value 1: " << value1 << endl;
        cout << "value 2: " << value2 << endl;
        cout << "Addition: " << add() << endl;
        cout << "Substraction: " << substract() << endl;
        cout << "Multiplication: " << multiply() << endl;

        try {
            cout << "Division: " << divide() << endl;
        } catch (const exception& e) {
            cout << "Division error: " << e.what() << endl;
        }

        cout << "Larger Value: " << findLarger() << endl;
        cout << "smaller Value: " << findSmaller() << endl;
    }
};


// Full template specialization for string
template <>
class Calculator<string> {
private:
    string value1;
    string value2;

public:
    Calculator(string v1, string v2) : value1(v1), value2(v2) {}

    void setValues(string v1, string v2) {
        value1 = v1;
        value2 = v2;
    }

    string add() const {
        return value1 + value2;
    }

    // These operations do not make sense for strings.
    // We provide them so the class has a similar interface,
    // but they throw exceptions if called.
    string substract() const {
        throw logic_error("Subtraction is not supported for string");
    }

    string multiply() const {
        throw logic_error("Multiplication is not supported for string");
    }

    string divide() const {
        throw logic_error("Division is not supported for string");
    }

    string findLarger() const {
        // For strings, this compares lexicographically.
        return (value1 < value2) ? value2 : value1;
    }

    string findSmaller() const {
        // For strings, this compares lexicographically.
        return (value1 < value2) ? value1 : value2;
    }

    void displayResults() const {
        cout << "value 1: " << value1 << endl;
        cout << "value 2: " << value2 << endl;
        cout << "Addition: " << add() << endl;
        cout << "Substraction: not supported for string" << endl;
        cout << "Multiplication: not supported for string" << endl;
        cout << "Division: not supported for string" << endl;
        cout << "Larger Value: " << findLarger() << endl;
        cout << "smaller Value: " << findSmaller() << endl;
    }
};


int main() {
    Calculator<int> intCalc(20, 4);
    cout << "=== Integer Calculator ===" << endl;
    intCalc.displayResults();

    cout << endl;

    Calculator<string> stringCalc("Hello ", "World");
    cout << "=== String Calculator ===" << endl;
    stringCalc.displayResults();

    cout << endl;

    Calculator<double> doubleCalc(10.5, 0.0);
    cout << "=== Double Calculator ===" << endl;
    doubleCalc.displayResults();

    return 0;
}
