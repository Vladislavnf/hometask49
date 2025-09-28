#include <iostream>
#include <cstring>
using namespace std;


class MyString {
protected:
    char* str;
    size_t length;

public:
    
    MyString() : str(nullptr), length(0) {}

    
    MyString(const char* s) {
        if (s) {
            length = strlen(s);
            str = new char[length + 1];
            strcpy(str, s);
        }
        else {
            str = nullptr;
            length = 0;
        }
    }

    
    MyString(const MyString& other) {
        length = other.length;
        str = new char[length + 1];
        strcpy(str, other.str);
    }

    
    MyString& operator=(const MyString& other) {
        if (this != &other) {
            delete[] str;
            length = other.length;
            str = new char[length + 1];
            strcpy(str, other.str);
        }
        return *this;
    }

    
    size_t Length() const { return length; }

    
    void Clear() {
        delete[] str;
        str = nullptr;
        length = 0;
    }

    
    MyString operator+(const MyString& other) const {
        MyString result;
        result.length = length + other.length;
        result.str = new char[result.length + 1];
        strcpy(result.str, str);
        strcat(result.str, other.str);
        return result;
    }

    
    MyString& operator+=(const MyString& other) {
        char* temp = new char[length + other.length + 1];
        strcpy(temp, str ? str : "");
        strcat(temp, other.str ? other.str : "");
        delete[] str;
        str = temp;
        length += other.length;
        return *this;
    }

    
    bool operator==(const MyString& other) const {
        return strcmp(str, other.str) == 0;
    }

    bool operator!=(const MyString& other) const {
        return !(*this == other);
    }

    
    void Print() const {
        cout << (str ? str : "") << endl;
    }

    
    virtual ~MyString() {
        delete[] str;
    }
};


class BitString : public MyString {
public:
    
    BitString() : MyString() {}

   
    BitString(const char* s) {
        bool valid = true;
        for (size_t i = 0; s[i] != '\0'; i++) {
            if (s[i] != '0' && s[i] != '1') {
                valid = false;
                break;
            }
        }
        if (valid) {
            length = strlen(s);
            str = new char[length + 1];
            strcpy(str, s);
        }
        else {
            str = nullptr;
            length = 0;
        }
    }

    
    BitString(const BitString& other) : MyString(other) {}

    
    BitString& operator=(const BitString& other) {
        if (this != &other) {
            MyString::operator=(other);
        }
        return *this;
    }

   
    void Negate() {
        if (!str) return;
        
        for (size_t i = 0; i < length; i++) {
            str[i] = (str[i] == '0') ? '1' : '0';
        }
        
        for (int i = length - 1; i >= 0; i--) {
            if (str[i] == '0') {
                str[i] = '1';
                break;
            }
            else {
                str[i] = '0';
            }
        }
    }

    
    BitString operator+(const BitString& other) const {
        int a = ToInt();
        int b = other.ToInt();
        int sum = a + b;
        return FromInt(sum, max(length, other.length));
    }

    BitString& operator+=(const BitString& other) {
        *this = *this + other;
        return *this;
    }

    bool operator==(const BitString& other) const {
        return strcmp(str, other.str) == 0;
    }

    bool operator!=(const BitString& other) const {
        return !(*this == other);
    }

    
    int ToInt() const {
        if (!str) return 0;
        int value = 0;
        bool negative = (str[0] == '1'); 
        for (size_t i = 0; i < length; i++) {
            value = (value << 1) + (str[i] - '0');
        }
        if (negative) { 
            value -= (1 << length);
        }
        return value;
    }

    static BitString FromInt(int num, int bits) {
        BitString res;
        res.length = bits;
        res.str = new char[bits + 1];
        for (int i = bits - 1; i >= 0; i--) {
            res.str[i] = (num & 1) ? '1' : '0';
            num >>= 1;
        }
        res.str[bits] = '\0';
        return res;
    }
};


int main() {
    cout << "===== Рядок =====" << endl;
    MyString s1("Hello");
    MyString s2(" World");
    MyString s3 = s1 + s2;
    s3.Print();

    cout << "===== Бітовий рядок =====" << endl;
    BitString b1("0110"); 
    BitString b2("0011"); 
    BitString sum = b1 + b2; 
    sum.Print();

    b1.Negate();
    cout << "Негативне значення: ";
    b1.Print();

    return 0;
}
