#include <iostream>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

class Array {
protected:
    int *data;
    int size;

public:
    Array(int size) {
        this->size = size;
        data = new int[size];
        for (int i = 0; i < size; i++) data[i] = 0;
    }

    Array(const Array &other) {
        size = other.size;
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    virtual ~Array() {
        delete[] data;
    }

    void printArray() {
        for (int i = 0; i < size; i++) {
            cout << "data[" << i << "] = " << data[i] << endl;
        }
    }

    void setArray() {
        int value;
        for (int i = 0; i < size; i++) {
            cout << "Enter value for data[" << i << "] [-100 to 100]: ";
            cin >> value;
            if (-100 <= value && value <= 100) {
                data[i] = value;
            } else {
                cerr << "Error: Value out of range." << endl;
                i--;
            }
        }
    }

    void setArray2(int index, int value) {
        if (0 <= index && index < size && -100 <= value && value <= 100) {
            data[index] = value;
        } else {
            cerr << "Error: Invalid index or value out of range." << endl;
        }
    }

    void getArray() {
        int index;
        for (int i = 0; i < size; i++) {
            cout << "Enter index to retrieve [0 to " << size - 1 << "]: ";
            cin >> index;
            if (0 <= index && index < size) {
                cout << "data[" << index << "] = " << data[index] << endl;
            } else {
                cerr << "Error: Invalid index." << endl;
                i--;
            }
        }
    }

    void getArray2(int index) {
        if (0 <= index && index < size) {
            cout << "data[" << index << "] = " << data[index] << endl;
        } else {
            cerr << "Error: Invalid index." << endl;
        }
    }

    void newArray(int newsize) {
        if (newsize <= size) {
            cerr << "Error: New size must be greater than current size." << endl;
            return;
        }
        int *newdata = new int[newsize];
        for (int i = 0; i < size; i++) newdata[i] = data[i];
        for (int i = size; i < newsize; i++) newdata[i] = 0;
        delete[] data;
        data = newdata;
        size = newsize;
        int value;
        cout << "Enter value for new last element data[" << size - 1 << "] [-100 to 100]: ";
        cin >> value;
        setArray2(size - 1, value);
    }

    void sumArray(const Array &b)  {
        int newsize = max(size, b.size);
        int *newdata = new int[newsize];

        for (int i = 0; i < size; i++) newdata[i] = data[i];
        for (int i = size; i < newsize; i++) newdata[i] = 0;
        for (int i = 0; i < b.size; i++) newdata[i] += b.data[i];
        
        delete[] data;
        data = newdata;
        size = newsize;
    }

    void diffArray(const Array &b)  {
        int newsize = max(size, b.size);
        int *newdata = new int[newsize];

        for (int i = 0; i < size; i++) newdata[i] = data[i];
        for (int i = size; i < newsize; i++) newdata[i] = 0;
        for (int i = 0; i < b.size; i++) newdata[i] -= b.data[i];
        
        delete[] data;
        data = newdata;
        size = newsize;
    }

    virtual void saveToFile() = 0;
};

class ArrTxt : public Array {
public:
    ArrTxt(int size) : Array(size) {}

    void saveToFile() override {
        string filename = getFileName(".txt");
        ofstream file(filename);

        for (int i = 0; i < size; i++)
            file << data[i] << endl;

        file.close();
        cout << "Saved to " << filename << endl;
    }

private:
    string getFileName(const string& ext) {
        time_t now = time(nullptr);
        tm* t = localtime(&now);

        stringstream ss;
        ss << 1900 + t->tm_year << "-"
           << setw(2) << setfill('0') << t->tm_mon + 1 << "-"
           << setw(2) << setfill('0') << t->tm_mday << "_"
           << setw(2) << setfill('0') << t->tm_hour << "-"
           << setw(2) << setfill('0') << t->tm_min << "-"
           << setw(2) << setfill('0') << t->tm_sec
           << ext;

        return ss.str();
    }
};

class ArrCSV : public Array {
public:
    ArrCSV(int size) : Array(size) {}

    void saveToFile() override {
        string filename = getFileName(".csv");
        ofstream file(filename);

        for (int i = 0; i < size; i++) {
            file << data[i];
            if (i != size - 1) file << ",";
        }

        file.close();
        cout << "Saved to " << filename << endl;
    }

private:
    string getFileName(const string& ext) {
        time_t now = time(nullptr);
        tm* t = localtime(&now);

        stringstream ss;
        ss << 1900 + t->tm_year << "-"
           << setw(2) << setfill('0') << t->tm_mon + 1 << "-"
           << setw(2) << setfill('0') << t->tm_mday << "_"
           << setw(2) << setfill('0') << t->tm_hour << "-"
           << setw(2) << setfill('0') << t->tm_min << "-"
           << setw(2) << setfill('0') << t->tm_sec
           << ext;

        return ss.str();
    }
};

int main() {
    Array* arr;

    arr = new ArrTxt(5);
    arr->setArray();
    arr->saveToFile();
    delete arr;

    arr = new ArrCSV(5);
    arr->setArray();
    arr->saveToFile();
    delete arr;
}