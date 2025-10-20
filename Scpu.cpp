#include "Scpu.hpp"
#include <iostream>
#include <vector>


class Memory
{
private:
    std::vector<int> memory;
public:
    Memory()
    {
        memory=std::vector<int>(0);
    }
    
    Memory(int x)
    {
        memory=std::vector<int>(x,0);
    }
    
    int read(int x)
    {
        if(x>=0 && x<=memory.size())
            return memory[x];
        else
            return -1;
    }
    
    void write(int x, int y)
    {
        if(x>=0 && x<=memory.size())
            memory[x]=y;
    }
    
};

Memory memory(100);

class Scpu
{
private:
  std::vector<int> reg;
  int accumalator;
//Memory memory;
  
public:
  Scpu(int x)
{
//memory=Memory(x);
  accumalator = 0;
}


void load(int address)
{
  if(address >= 0)
    accumalator=memory.read(address);
}

void store(int address)
{
  if(address >= 0)
      memory.write(address,accumalator);
}

void add() {
    accumalator = reg[0];
    accumalator += reg[1];
    reg.push_back(accumalator);
    }

void subtract() {
    accumalator = reg[0];
    accumalator += reg[1];
    reg.push_back(accumalator);
    }

void multiply() {
    accumalator = reg[0];
    accumalator += reg[1];
    reg.push_back(accumalator);
    }

void divide() {
    accumalator = reg[0];
    accumalator += reg[1];
    reg.push_back(accumalator);
    }
    
void compare(int x, int y)
    {
    if(x>y)
        accumalator= 1;
    else if(x<y)
        accumalator= -1;
    else
        accumalator= 0;
    
    reg.push_back(accumalator);
}
    
void sor(int x, int y)
    {
        if(x==1 || y==1)
            accumalator=1;
        else
            accumalator=0;
    
    reg.push_back(accumalator);
    }
    
void sand(int x, int y)
    {
        if(x==1 && y==1)
            accumalator=1;
        else
            accumalator=0;
    
    reg.push_back(accumalator);
    }
    
void snot(int x)
    {
        if(x==1)
            accumalator=0;
        else
            accumalator=1;
    
    reg.push_back(accumalator);
    }

};

class Number
{
private:
int val;
Scpu cpu;

public:
Number() : cpu(10), val(0) {}

Number(int x) : cpu(10), val(x) {}

void operator=(int x)
{
    val=x;
}
    
void operator+(int x)
{
cpu.load(val);
cpu.load(x);
cpu.add();
}

void operator-(int x)
{
cpu.load(val);
cpu.load(x);
cpu.subtract();
}
    
void operator*(int x)
{
cpu.load(val);
cpu.load(x);
cpu.multiply();
}

void operator/(int x)
{
cpu.load(val);
cpu.load(x);
cpu.divide();
}

};

