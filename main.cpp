#include <iostream>
#include <list>
#include <memory>
#include <string>
using namespace std;

class IObserver{
    public:
    virtual ~IObserver() = default;
    virtual void update(const string& message) = 0;
};

class ISubject {
    public:
    virtual ~ISubject() = default;
    virtual void attach(IObserver * observer) = 0;
    virtual void detach(IObserver *observer) = 0;
    virtual void notify() = 0;
};

class Subject : public ISubject {
    protected:
    list<IObserver*> observers;
    string message;
    public:
    virtual ~Subject() = default;

    void attach(IObserver * observer) override {
        observers.push_back(observer);
    }

    void detach(IObserver *observer) override {
        observers.remove(observer);
    }

    void notify() override {
        list<IObserver *>::iterator iterator = observers.begin();
        while (iterator != observers.end()) {
            (*iterator)->update(message);
            ++iterator;
        }
    }
};

class Player : public IObserver {
    private:
    string name;
    public:
    Player(const string& name) : name(name) {}

    void update(const string& message) override {
        cout << name << ": " << message << endl;
    }
};

class Shield : public Subject {
    protected:
    int durability;
    public:
    Shield(int newDurability) : durability(newDurability) {}
    virtual ~Shield() = default;
    virtual string getDefenseInfo() const = 0;

    void useShield() {
        if (durability > 0) {
            durability--;
            this->message = getDefenseInfo() + " [Wytrzymalosc broni: " + to_string(durability) + "].";
            notify();

            if (durability == 0) {
                this->message = "Tarcza sie zniszczyla.";
                notify();
            }
        }
        else {
            this->message = "Nie mozesz sie bronic bez tarczy.";
            notify();
        }
    }
};

class Sword : public Subject {
    protected:
    int durability;
    public:
    Sword(int newDurability) : durability(newDurability) {}
    virtual ~Sword() = default;

    virtual string getAttackInfo() const = 0;


    void useSword() {
        if (durability > 0) {
            durability--;
            this->message = getAttackInfo() +" [Wytrzymalosc broni: " + to_string(durability) + "].";
            notify();
            if (durability == 0) {
                this->message = "Miecz sie zniszczyl.";
                notify();
            }
        }
        else {
            this->message = "Nie mozesz atakowac bez miecza.";
            notify();
        }
    }
};

class WoodenSword : public Sword {
    public:
    WoodenSword() : Sword(2) {}
    string getAttackInfo() const override {
        return "Atak drewnianym mieczem [+5 obrazen]";
    }
};

class IronSword : public Sword {
    public:
    IronSword() : Sword(3) {}
    string getAttackInfo() const override {
        return "Atak zelaznym mieczem [+10 obrazen]";
    }
};

class WoodenShield : public Shield {
    public:
    WoodenShield() : Shield(2) {}
    string getDefenseInfo() const override {
        return "Obrona drewniana tarcza [-5% obrazen]";
    }
};

class IronShield : public Shield {
    public:
    IronShield() : Shield(3) {}
    string getDefenseInfo() const override {
        return "Obrona Zelazna tarcza [-10% obrazen]";
    }
};

class WeaponFactory {
    public:
    virtual ~WeaponFactory() = default;
    virtual Sword* makeSword() = 0;
    virtual Shield* makeShield() = 0;
};

class WoodenWeponFactory : public WeaponFactory {
    public:
    Sword* makeSword() override {
        return new WoodenSword;
    }

    Shield* makeShield() override {
        return new WoodenShield;
    }
};

class IronWeaponFactory : public WeaponFactory {
    public:
    Sword* makeSword() override {
        return new IronSword;
    }

    Shield* makeShield() override {
        return new IronShield;
    }
};

int main() {
    Player p1("Marian");
    Player p2("Pawel");

    WoodenWeponFactory *woodenFactory = new WoodenWeponFactory();
    Sword *woodenSword = woodenFactory->makeSword();
    woodenSword->attach(&p1);
    Shield *woodenShield = woodenFactory->makeShield();
    woodenShield->attach(&p1);

    for (int i = 0; i < 4; i++) {
        woodenSword->useSword();
    }

    cout << endl;

    for (int i = 0; i < 4; i++) {
        woodenShield->useShield();
    }

    cout << endl << endl;

    IronWeaponFactory *ironFactory = new IronWeaponFactory();
    Sword *ironSword = ironFactory->makeSword();
    ironSword->attach(&p2);
    Shield *ironShield = ironFactory->makeShield();
    ironShield->attach(&p2);

    for (int i = 0; i < 4; i++) {
        ironSword->useSword();
    }

    cout << endl;

    for (int i = 0; i < 4; i++) {
        ironShield->useShield();
    }

    woodenSword->detach(&p1);
    woodenShield->detach(&p1);
    ironSword->detach(&p1);
    ironShield->detach(&p1);

    return 0;
}