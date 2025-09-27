#include <iostream>
#include <Windows.h>
#include <cstring>

using namespace std;


//   1

class homePet {
protected:
	string name;
	string feed;
public:
	homePet(const string& n, const string& f) : name(n), feed(f) { }

	virtual void Info() const {
		cout << "Имя: " << name << ", питание: " << feed << endl << endl;
	}

	virtual ~homePet() { }
};

class Dog : public homePet {
public:
	Dog(const string& n, const string& f) : homePet(n, f) { }

	void Info() const override {
		cout << "Собака " << endl; 
		homePet::Info();               // избежала рекурсию
	}
};

class Cat : public homePet {
public:
	Cat(const string& n, const string& f) : homePet(n, f) { }

	void Info() const override {
		cout << "Кот " << endl;
		homePet::Info();
	}
};

class Parrot : public homePet {
public:
	Parrot(const string& n, const string& f) : homePet(n, f) {}

	void Info() const override {
		cout << "Попугай " << endl;
		homePet::Info();
	}
};

     //   2

class String {
protected:
	char* str;
	int length;
public:
	String() : str(nullptr), length(0) { }

	String(const char* s) {
		if (s) {
			length = strlen(s);
			str = new char[length + 1];
			strcpy_s(str, length + 1, s);
		}
		else {
			str = nullptr;
			length = 0;
		}
	}

	String(const String& other) {
		if (other.str) {
			length = other.length;
			str = new char[length + 1];
			strcpy_s(str, length + 1, other.str);
		}
		else {
			str = nullptr;
			length = 0;
		}
	}

	String& operator=(const String& other) {
		if (this != &other) {
			delete[] str;

			if (other.str) {
				length = other.length;
				str = new char[length + 1];
				strcpy_s(str, length + 1, other.str);
			}
			else {
				str = nullptr;
				length = 0;
			}
		}
		return *this;
	}

	int GetLength() const {
		return length;

		int length = 0;

		if (str[length] != '\0') {
			length++;
		}
		return length;
	}
	
	void Clear() {
		delete[] str;
		str = nullptr;
	}

	virtual ~String() {
		delete[] str;
	}

	String operator+(const String& other) const {
		String result;
		result.length = length + other.length;
		result.str = new char[result.length + 1];

		for (int i = 0; i < length; i++) {
			result.str[i] = str[i];
		}
		for (int i = 0; i < other.length; i++) {
			result.str[length + i] = other.str[i];
		}

		result.str[result.length] = '\0';

		return result;
	}

	String& operator+=(const String& other) {
		int newLength = length + other.length;
		char* newStr = new char[newLength + 1];

		for (int i = 0; i < length; i++) {
			newStr[i] = str[i];
		}
		for (int i = 0; i < other.length; i++) {
			newStr[length + i] = other.str[i];
		}
		newStr[newLength] = '\0';

		delete[] str;

		str = newStr;
		length = newLength;

		return *this;
	}

	bool operator==(const String& other) const {
		if (str == nullptr && other.str == nullptr) {
			return true;
		}
		else if (str == nullptr || other.str == nullptr) {
			return false;
		}
		return strcmp(str, other.str) == 0;
	}

	bool operator!=(const String& other) const {
		return !(*this == other);
	}

	void Print() const {
		if (str) {
			cout << str;
		}
		else {
			cout << "Строка пуста";
		}
	}
};



class BitString : public String {
private:

	bool realBitString(const char* s) const {   // проверяю, чтобы строка содерж. 0 и 1
		if (!s) {
			return false;
		}
		for (int i = 0; s[i] != '\0'; i++) {
			if (s[i] != '0' && s[i] != '1') {
				return false;
			}
		}
		return true;
	}
public:
	BitString() : String() { }

	BitString(const char* s = nullptr) : String() {
		if (realBitString(s)) {
			length = strlen(s);
			str = new char[length + 1];
			strcpy_s(str, length + 1, s);
		}
		else {
			str = nullptr;
			length = 0;
		}
	}

	BitString(const BitString& other) : String(other) { }

	BitString& operator=(const BitString& other) { 
		String::operator=(other);
		return *this;
	}

	~BitString() override { }

	void ChangeSign() {           //  т.е нужно заменить 1 на 0 и наоборот. Получится то же число , но отриц.
		for (int i = 0; i < length; i++) {
			if (str[i] == '0') {
				str[i] = '1';
			}
			else {
				str[i] = '0';
			}
		}
		
		for (int i = length - 1; i >= 0; i--) {
			if (str[i] == '0') {
				str[i] = '1';   // нашла 0, превращ. в 1
				break;
			}
			else {
				str[i] = '0';
			}
		}
	}

	BitString& operator+=(const BitString& other) {
		String::operator+=(other);
		return *this;
	}

	BitString operator+(const BitString& other) const {
		BitString result(*this);
		result += other;
		return result;
	}
};


int main()
{
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);

	//   1


	Dog dog("Арес", "говядина");
	Cat cat("Феликс", "молоко");
	Parrot parrot("Кеша", "бананы");

	dog.Info();
	cat.Info();
	parrot.Info();

	//   2

	BitString b1("1101");
	BitString b2("10110");

	cout << "b1 = ";
	b1.Print();
	cout << endl;
	cout << "b2 = ";
	b2.Print();
	cout << endl;

	BitString sum = b1 + b2;
	cout << "Sum: ";
	sum.Print();
	cout << endl;

	b1.ChangeSign();
	b1.Print();
	cout << endl;



}
