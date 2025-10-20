#include <iostream>
#include <vector>

class Memory {
private:
  std::vector<double> memory;

public:
  Memory() { memory = std::vector<double>(0); }

  Memory(double x) { memory = std::vector<double>(x); }

  double find(double val) { // insert value, return location
    for (int i = memory.size() - 1; i >= 0; i--)
      if (memory[i] == val)
        return i;

    std::cout << "find error" << std::endl;
    return -1;
  }

  double read(double loc) { // insert location, return value
    if (loc >= 0 && loc < memory.size())
      return memory[loc];
    else
      std::cout << "read error" << std::endl;
    return -1;
  }

  void write(double x) { memory.push_back(x); } // add to memory
};
Memory Memory(100); // memory object that everything uses
// END OF MEMORY CLASS-----------------------------------------

class Scpu {
private:
  std::vector<double> reg;
  double accumalator;

public:
  Scpu() { accumalator = 0; }

  void load(double value) {
    reg.push_back(Memory.read(Memory.find(value)));
  } // memory to cpu

  void store(double value) { Memory.write(reg[value]); } // cpu to memory

  // Math operators
  void add() {
    accumalator = reg[reg.size() - 1] + reg[reg.size() - 2];
    reg.push_back(accumalator);
    Memory.write(reg[reg.size() - 1]);
  }

  void subtract() {
    accumalator = reg[reg.size() - 2] - reg[reg.size() - 1];
    reg.push_back(accumalator);
    Memory.write(reg[reg.size() - 1]);
  }

  void multiply() {
    accumalator = reg[reg.size() - 1] * reg[reg.size() - 2];
    reg.push_back(accumalator);
    Memory.write(reg[reg.size() - 1]);
  }

  void divide() {
    if (reg[reg.size() - 1] == 0) {
      std::cout << "divide by zero error" << std::endl;
      reg.push_back(-1);
      Memory.write(reg[reg.size() - 1]);
    } else {
      accumalator = reg[reg.size() - 2] / reg[reg.size() - 1];
      reg.push_back(accumalator);
      Memory.write(reg[reg.size() - 1]);
    }
  }

  // comparison operators
  void compare() {
    if (reg[reg.size() - 2] > reg[reg.size() - 1])
      reg.push_back(1);
    else
      reg.push_back(0);

    Memory.write(reg[reg.size() - 1]);
  }

  void equal() {
    if (reg[reg.size() - 2] == reg[reg.size() - 1])
      reg.push_back(1);
    else
      reg.push_back(0);

    Memory.write(reg[reg.size() - 1]);
  }

  void sor() {
    if (reg[reg.size() - 1] == 1 || reg[reg.size() - 2] == 1)
      accumalator = 1;
    else
      accumalator = 0;

    reg.push_back(accumalator);
  }

  void sand() {
    if (reg[reg.size() - 1] == 1 && reg[reg.size() - 2] == 1)
      accumalator = 1;
    else
      accumalator = 0;

    reg.push_back(accumalator);
  }

  void snot() {
    if (reg[reg.size() - 1] == 1)
      accumalator = 0;
    else
      accumalator = 1;

    reg.push_back(accumalator);
  }

  double last() { return reg[reg.size() - 1]; }

  void print() { std::cout << accumalator << std::endl; }
};
Scpu cpu; // cpu object that everything uses
// END OF SCPU CLASS-------------------------------------------

class Number {
private:
  int val;

public:
  Number() : val(0) {}
  Number(int x) {
    val = x;
    Memory.write(val);
  }

  void operator=(int x) {
    val = x;
    Memory.write(val);
  }

  // MATH OPERATORS

  int operator+(int x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.add();
    return Memory.read(Memory.find(cpu.last()));
  }

  int operator+(Number x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.add();
    return Memory.read(Memory.find(cpu.last()));
  }

  int operator-(int x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.subtract();
    return Memory.read(Memory.find(cpu.last()));
  }

  int operator-(Number x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.subtract();
    return Memory.read(Memory.find(cpu.last()));
  }

  int operator*(int x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.multiply();
    return Memory.read(Memory.find(cpu.last()));
  }

  int operator*(Number x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.multiply();
    return Memory.read(Memory.find(cpu.last()));
  }

  int operator/(int x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.divide();
    return Memory.read(Memory.find(cpu.last()));
  }

  int operator/(Number x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.divide();
    return Memory.read(Memory.find(cpu.last()));
  }

  // COMPARISON OPERATORS
  bool operator>(int x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.compare();
    return Memory.read(Memory.find(cpu.last()));
  }

  bool operator>(Number x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.compare();
    return Memory.read(Memory.find(cpu.last()));
  }

  bool operator<(int x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.compare();
    if (Memory.read(Memory.find(cpu.last())) == 1)
      return 0;
    else
      return 1;
  }

  bool operator<(Number x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.compare();
    if (Memory.read(Memory.find(cpu.last())) == 1)
      return 0;
    else
      return 1;
  }

  bool operator==(int x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.equal();
    return Memory.read(Memory.find(cpu.last()));
  }

  bool operator==(Number x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.equal();
    return Memory.read(Memory.find(cpu.last()));
  }

  int read() { return val; }
};

// END OF NUMBER CLASS-----------------------------------------

class Big {
protected:
  double val;

public:
  Big() : val(0) {}
  Big(double x) {
    val = x;
    Memory.write(val);
  }

  void operator=(double x) {
    val = x;
    Memory.write(val);
  }

  // MATH OPERATORS
  double operator+(double x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.add();
    return Memory.read(Memory.find(cpu.last()));
  }

  double operator+(Big x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.add();
    return Memory.read(Memory.find(cpu.last()));
  }

  double operator-(double x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.subtract();
    return Memory.read(Memory.find(cpu.last()));
  }

  double operator-(Big x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.subtract();
    return Memory.read(Memory.find(cpu.last()));
  }

  double operator*(double x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.multiply();
    return Memory.read(Memory.find(cpu.last()));
  }

  double operator*(Big x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.multiply();
    return Memory.read(Memory.find(cpu.last()));
  }

  double operator/(double x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.divide();
    return Memory.read(Memory.find(cpu.last()));
  }

  double operator/(Big x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.divide();
    return Memory.read(Memory.find(cpu.last()));
  }

  // COMPARISON OPERATORS

  bool operator>(double x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.compare();
    return Memory.read(Memory.find(cpu.last()));
  }

  bool operator>(Big x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.compare();
    return Memory.read(Memory.find(cpu.last()));
  }

  bool operator<(double x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.compare();
    if (Memory.read(Memory.find(cpu.last())) == 1)
      return 0;
    else
      return 1;
  }

  bool operator<(Big x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.compare();
    if (Memory.read(Memory.find(cpu.last())) == 1)
      return 0;
    else
      return 1;
  }

  bool operator==(double x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.equal();
    return Memory.read(Memory.find(cpu.last()));
  }

  bool operator==(Big x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.equal();
    return Memory.read(Memory.find(cpu.last()));
  }

  double read() { return val; }
};

// END OF BIG CLASS--------------------------------------------

class Letter {
private:
  char character;

public:
  Letter() : character('a') {}
  Letter(char c) : character(c) { Memory.write(static_cast<double>(c)); }

  void operator=(char c) {
    character = c;
    Memory.write(static_cast<double>(c));
  }

  bool operator==(char c) {
    Memory.write(c);
    cpu.load(static_cast<double>(character));
    cpu.load(static_cast<double>(c));
    cpu.equal();
    return Memory.read(Memory.find(cpu.last()));
  }

  bool operator==(Letter l) {
    cpu.load(static_cast<double>(character));
    cpu.load(static_cast<double>(l.read()));
    cpu.equal();
    return Memory.read(Memory.find(cpu.last()));
  }

  char read() { return character; }
};

// END OF LETTER CLASS-----------------------------------------

class Word {
private:
  std::vector<Letter> letters;

public:
  Word(std::string str) {
    for (char c : str) {
      letters.push_back(Letter(c));
    }
  }

  void operator=(std::string str) {
    letters.clear();
    for (char c : str) {
      letters.push_back(Letter(c));
    }
  }

  void print() {
    for (Letter letter : letters) {
      std::cout << letter.read();
    }
    std::cout << std::endl;
  }

  std::string read() {
    std::string str;
    for (Letter letter : letters) {
      str += letter.read();
    }
    return str;
  }

  // these two lines are from chatgpt
  std::vector<Letter>::iterator begin() { return letters.begin(); }
  std::vector<Letter>::iterator end() { return letters.end(); }
};

// END OF WORD CLASS-------------------------------------------

class Binary {
private:
  bool val;

public:
  Binary() : val(0) {}
  Binary(bool x) { val = x; }

  void operator=(bool x) { val = x; }

  bool operator==(bool x) {
    Memory.write(x);
    cpu.load(val);
    cpu.load(x);
    cpu.equal();
    return Memory.read(Memory.find(cpu.last()));
  }

  bool operator==(Binary x) {
    cpu.load(val);
    cpu.load(x.val);
    cpu.equal();
    return Memory.read(Memory.find(cpu.last()));
  }
};

// END OF BINARY CLASS-----------------------------------------

class Stuff {
private:
public:
  // printing
  void newLine() { std::cout << '\n'; }

  // data types
  void operator<<(int i) { std::cout << i; }
  void operator<<(double d) { std::cout << d; }
  void operator<<(char c) { std::cout << c; }
  void operator<<(std::string s) { std::cout << s; }

  // my data types
  void operator<<(Number n) { std::cout << n.read(); }
  void operator<<(Big b) { std::cout << b.read(); }
  void operator<<(Letter l) { std::cout << l.read(); }
  void operator<<(Word w) { std::cout << w.read(); }

  // input
  void operator>>(int &i) { std::cin >> i; }
  void operator>>(double &d) { std::cin >> d; }
  void operator>>(char &c) { std::cin >> c; }
  void operator>>(std::string &s) { std::cin >> s; }
};

Stuff Stuff;
// END OF STUFF CLASS