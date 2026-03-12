#include <iostream>
#include <algorithm>
using namespace  std;

class String {
private:
    char* data;

    size_t len(const char* str) const {
        if (!str) return 0;
        size_t len = 0;
        while (str[len]!='\0') {
            len++;
        }
        return len;
    }

    void copy(char* dest, const char* from) {
        if (!from) {
            dest[0] = '\0';
            return;
        }
        for (size_t i = 0; i <= len(from); i++) {
            dest[i] = from[i];
        }
    }
public:
    String() {
        data = new char[1];
        data[0] = '\0';
    }

    String(const String& other) {
        data = new char[len(other.data)+1];
        copy(data, other.data);
    }

    String(const char* data) {
        if (data == nullptr) {
            this->data = new char[1];
            this->data[0] = '\0';
        } else {
            this->data = new char[len(data)+1];
            copy(this->data, data);
        }
    }

    ~String() {
        delete[] data;
    }

    String& operator=(const String& other) {
        if (this != &other) {
            delete[] data;
            data = new char[len(other.data)+1];
            copy(data, other.data);
        }
        return *this;
    }

    String& operator+=(const String& other) {
        size_t l1 = len(data);
        size_t l2 = len(other.data);
        char* tmp = new char[l1 + l2 + 1];
        for (size_t i = 0; i < l1; i++) {
            tmp[i] = data[i];
        }
        for (size_t i = 0; i < l2; i++) {
            tmp[l1 + i] = other.data[i];
        }
        tmp[l1 + l2] = '\0';
        delete[] data;
        data = tmp;
        return *this;
    }

    String& operator*=(unsigned int m) {
        if (m == 0) {
            delete[] data;
            data = new char[1];
            data[0] = '\0';
            return *this;
        }
        size_t l = len(data);
        if (l == 0) return *this;
        size_t new_len = l * m;
        char* tmp = new char[new_len + 1];
        for (unsigned int i = 0; i < m; i++) {
            for (size_t j = 0; j < l; j++) {
                tmp[i * l + j] = data[j];
            }
        }
        tmp[new_len] = '\0';
        delete[] data;
        data = tmp;
        return *this;
    }

    bool operator==(const String& other) const {
        size_t l1 = len(data);
        size_t l2 = len(other.data);
        if (l1 != l2) return false;
        for (size_t i = 0; i < l1; i++) {
            if (data[i] != other.data[i]) return false;
        }
        return true;
    }

    bool operator<(const String& other) const {
        size_t l1 = len(data);
        size_t l2 = len(other.data);
        size_t min_len = std::min(l1, l2);
        for (size_t i = 0; i < min_len; i++) {
            if (data[i] < other.data[i]) return true;
            if (data[i] > other.data[i]) return false;
        }
        return l1 < l2;
    }

    size_t Find(const String& sub) const {
        size_t l1 = len(data);
        size_t l2 = len(sub.data);
        if (l2 == 0) return 0;
        if (l2 > l1) return static_cast<size_t>(-1);
        for (size_t i = 0; i <= l1 - l2; i++) {
            bool found = true;
            for (size_t j = 0; j < l2; j++) {
                if (data[i + j] != sub.data[j]) {
                    found = false;
                    break;
                }
            }
            if (found) return i;
        }
        return static_cast<size_t>(-1);
    }

    void Replace(char oldSym, char newSym) {
        for (size_t i = 0; i < len(data); i++) {
            if (data[i] == oldSym) {
                data[i] = newSym;
            }
        }
    }

    size_t Size() const {
        return len(data);
    }

    bool Empty() const {
        return len(data) == 0;
    }

    char operator[](size_t index) const {
        return data[index];
    }

    char& operator[](size_t index) {
        return data[index];
    }

    void RTrim(char sym) {size_t l = len(data);
        size_t i = l;
        while (i > 0 && data[i - 1] == sym) {
            i--;
        }
        if (i != l) {
            data[i] = '\0';
        }
    }

    void LTrim(char sym) {
        size_t l = len(data);
        size_t start = 0;
        while (start < l && data[start] == sym) {
            start++;
        }
        if (start > 0) {
            for (size_t i = 0; i <= l - start; i++) {
                data[i] = data[start + i];
            }
        }
    }

    void swap(String& oth) {
        std::swap(data, oth.data);
    }
    friend std::ostream& operator<<(std::ostream&, const String&);
};

std::ostream& operator<<(std::ostream& os, const String& s) {
    if (s.data) {
        os << s.data;
    }
    return os;
}

String operator+(const String& a, const String& b) {
    String res = a;
    res += b;
    return res;
}

String operator*(const String& a, unsigned int b) {
    String res = a;
    res *= b;
    return res;
}

bool operator!=(const String& a, const String& b) {
    return !(a == b);
}

bool operator>(const String& a, const String& b) {
    return b < a;
}

int main() {
    String s1 = "_world_";
    String s1_copy = s1;
    String s2 = "hello";
    cout << "str 1: \"" << s1 << "\"\n";
    cout << "str 2: \"" << s2 << "\"\n";
    s1_copy += s2;
    cout << "Concatenation: \"" << s1_copy << "\"\n";
    s2 *= 2;
    cout << "str 2 *= 2: \"" << s2 << "\"\n";
    bool eq = s1 == s2;
    cout << "str 2 == str 1: " << (eq ? "true" : "false") << "\n";
    bool less = s2 < s1;
    cout << "str 2 < str 1: " << (less ? "true" : "false") << "\n";
    size_t pos = s1.Find("string");
    if (pos != static_cast<size_t>(-1)) {
        cout << "find in s1 \"string\" " << pos << "\n";
    } else {
        cout << "find in s1 \"string\": not found\n";
    }
    s2.Replace('l', '9');
    cout << "replace 2 'l' with '9': \"" << s2 << "\"\n";
    cout << "Size of s1: " << s1.Size() << "\n";
    cout << "Is s1 empty: " << (s1.Empty() ? "true" : "false") << "\n";
    cout << "s1[3]: '" << s1[3] << "'\n";
    s1.RTrim('_');
    cout << "s1 RTrim '_': \"" << s1 << "\"\n";
    s1.LTrim('_');
    cout << "s1 LTrim '_': \"" << s1 << "\"\n";
    s1.swap(s2);
    cout << "swap: s1 = \"" << s1 << "\", s2 = \"" << s2 << "\"\n";
    String s3 = s1 + " " + s2;
    cout << "s1 + \" \" + s2 = \"" << s3 << "\"\n";
    String stars = String("*") * 10;
    cout << "10 stars: \"" << stars << "\"\n";
    cout << "s1 != s2: " << (s1 != s2 ? "true" : "false") << "\n";
    cout << "s1 > s2: " << (s1 > s2 ? "true" : "false") << "\n";

    return 0;
}