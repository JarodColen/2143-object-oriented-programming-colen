# CS 2143 - Worksheet 6

Name: Jarod Colen

Date: 10/16/26



### Question 1
    1.
        a. A car.
        b. A car.

    2. 
        a. A vehicle.
        b. A car.

    3. 
        a. A vehicle.
        b. A car.

    The first line didn't change because it was an object of car, and the  describe() in class car overwrites the describe() from class vehicle.

### Question 2
    1. declared, compile, static

    2. actual, run, dynamic

    3. pointer, reference

    4. forms

### Question 3
    1. Compile Time

    2. Run Time

    3. Compile Time

    4. Run Time

    5. Compile Time

    6. Run Time

### Question 4
```
It can't know which attack() to call because "rand() % 3" is determined at runtime. It forces it to use runtime polymorphism.
```


### Question 5
    1. 
        a. OK
        b. ~
        
    2. 
        a. Error
        b. first is a const but the override isn't

    3.  
        a. Error
        b. different parameter type, new one uses double instead of int

    4.  
        a. Error
        b. not virtual

    5.  
        a. Error
        b. capitalization is not the same

    6.  
        a. OK
        b. ~

### Question 6
``` 
Removing the "override" from line 2 would just cause it to be overloaded instead of overriding.
```


### Question 7
    1. The magnificent Merlin
        
    2. The powerful Conan

    3.  Merlin

    4.  Conan

    5.  The powerful Conan

### Question 8
```
Both lines are just accessing the Base class and not the derived classes. Using an & to pass by reference would fix byVal.
```

### Question 9
    1. 
        a. The powerful Conan
        b. Conan cleaves with an axe!

    2. 
        a. The magnificent Merlin
        b. Merlin swings wildly.

    3.  
        a. Vex
        b. Vex stabs from the shadows!

    4.  
        a. Bob
        b. Bob swings wildly.

### Question 10

| Polymophic Version | If/Else Version |
| ----------- | ----------- |
| You would just need to make a new class. You shouldn't have to change anything | You'd have to manually edit every function with "c.type" in it to now include the new bard. |
```
The for loop does not change in the polymophic version. 
If you forget to change a function, attack() doesn't have a base case and will probably do nothing, and printName will just say the name of the class without any title.
```


### Question 11
```
class Bard : public Character {
public:
    Bard(string n) : Character(n) {}
    void attack() override { cout << name << " plays a very loud lute!" << endl;}
};

party.push_back(make_unique<Bard>("Jaskier"));
```

### Question 12
    1. ~Base
        
    2. new int[100]

    3. Virtual, on the base class

    4. ~Derived ~Base


### Question 13
```
Yes it is still a problem, because there is no destructor in this version.
```

### Question 14
```
constructor, destructor
```

### Question 15
    1. N
        
    2. Y

    3. Y

    4. N

    5. Y

    6. Y

    7. Implement area() into Blob

### Question 16
    1. Pure Virtual function
        
    2. Interface


### Question 17
```
class Rectangle : public Shape {
    double width;
    double height;
public:
    Rectangle(double w, double h): Shape("rectangle"), width(w), height(h) {}
    double area() const override { return width * height; }
};
```


### Question 18
```
double totalArea(const vector<Shape*>& shapes) {
    double total = 0;
    for (auto* s : shapes) {
        total += s->area();
    }
    return total;
}
```


### Question 18.5...? part 8?
    1. 
        a. ...
        b. The base class needs virtual, not the child class
        
    2. 
        a. No
        b. The derived function is missing "const".
        c. The "override" keyword on the area class in square would fix it.

    3.  
        a. There's a memory leak.
        b. Fix 1: 
        c. Fix 2: 

    4.  
        a. No
        b. We don't know if Character contains "castSpell()", but its safe to assume not. c is an object of character, but castSpell() belongs to wizard.


### Question 19
| Vtable for  | Printname slot | Attack slot |
| ----------- | ----------- | ----------- |
| Character   | Character::printName() | Character::attack() |
| Warrior     | Warrior::printName()   | Warrior::attack() |
| Wizard      | Wizard::printName()    | Character::attack() |
| Rogue       | Character::printName() | Rogue::attack() |


### Question 20
    1. False
        
    2. True

    3. False

    4. False

    5. True 