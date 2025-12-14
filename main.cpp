#include <iostream>
#include <vector>
#include <type_traits>
#include <stdexcept>
#include <cmath>

using namespace std;

template <typename T>
class EvklArray {
private:
    vector<T> data;

public:
    EvklArray() = default;

    explicit EvklArray(size_t size) : data(size) {
    }

    size_t size() const {
        return data.size();
    }

    T& operator[](size_t index) {
        return data[index];
    }

    const T& operator[](size_t index) const {
        return data[index];
    }

    template <typename U = T>
    typename enable_if<is_arithmetic<U>::value, void>::type
        setChecked(const vector<U>& values) {
        if (values.size() != data.size()) {
            throw invalid_argument("Размеры массивов не совпадают");
        }
        for (size_t i = 0; i < data.size(); ++i) {
            data[i] = static_cast<T>(values[i]);
        }
    }

    friend ostream& operator<<(ostream& os, const EvklArray<T>& arr) {
        os << "[";
        for (size_t i = 0; i < arr.size(); ++i) {
            os << arr.data[i];
            if (i + 1 < arr.size()) {
                os << ", ";
            }
        }
        os << "]";
        return os;
    }

    double distanceTo(const EvklArray<T>& other) const {
        if (!is_arithmetic<T>::value) {
            throw bad_typeid();
        }
        if (data.size() != other.data.size()) {
            throw invalid_argument("Размеры массивов не совпадают");
        }
        double sum = 0.0;
        for (size_t i = 0; i < data.size(); ++i) {
            double left = static_cast<double>(data[i]);
            double right = static_cast<double>(other.data[i]);
            double diff = left - right;
            sum += diff * diff;
        }
        return sqrt(sum);
    }
};

int main() {
    try {
        EvklArray<int> first(3);
        EvklArray<int> second(3);

        first.setChecked(vector<int>{1, 2, 3});
        second.setChecked(vector<int>{4, 5, 6});

        cout << "Первый массив: " << first << endl;
        cout << "Второй массив: " << second << endl;

        double distInts = first.distanceTo(second);
        cout << "Расстояние между числовыми массивами: " << distInts << endl;

        EvklArray<string> words(2);
        words[0] = "привет";
        words[1] = "мир";

        cout << "Строковый массив: " << words << endl;

        double distStrings = words.distanceTo(words);
        cout << "Расстояние между строковыми массивами: " << distStrings << endl;
    }
    catch (const bad_typeid&) {
        cout << "Ошибка: расстояние определено только для числовых массивов" << endl;
    }
    catch (const invalid_argument& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
    catch (const exception& e) {
        cout << "Другое исключение: " << e.what() << endl;
    }

    return 0;
}