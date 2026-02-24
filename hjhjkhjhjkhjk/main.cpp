#include <iostream>
#include <vector>
#include <memory>
using namespace std;

class Obstacle;

class Participant {
protected:
    string name;
    int maxRun;
    int maxJump;
    bool active;

public:
    Participant(string name, int maxRun, int maxJump)
        : name(name), maxRun(maxRun), maxJump(maxJump), active(true) {
    }

    virtual void run(int distance) = 0;
    virtual void jump(int height) = 0;

    bool canRun(int distance) {
        return distance <= maxRun;
    }

    bool canJump(int height) {
        return height <= maxJump;
    }

    bool isActive() const {
        return active;
    }

    void deactivate() {
        active = false;
    }

    string getName() const {
        return name;
    }

    virtual ~Participant() {}
};

class Human : public Participant {
public:
    Human(string name, int maxRun, int maxJump)
        : Participant(name, maxRun, maxJump) {
    }

    void run(int distance) override {
        cout << "Людина " << name << " біжить " << distance << " м\n";
    }

    void jump(int height) override {
        cout << "Людина " << name << " стрибає " << height << " м\n";
    }
};

class Cat : public Participant {
public:
    Cat(string name, int maxRun, int maxJump)
        : Participant(name, maxRun, maxJump) {
    }

    void run(int distance) override {
        cout << "Кіт " << name << " біжить " << distance << " м\n";
    }

    void jump(int height) override {
        cout << "Кіт " << name << " стрибає " << height << " м\n";
    }
};

class Robot : public Participant {
public:
    Robot(string name, int maxRun, int maxJump)
        : Participant(name, maxRun, maxJump) {
    }

    void run(int distance) override {
        cout << "Робот " << name << " рухається " << distance << " м\n";
    }

    void jump(int height) override {
        cout << "Робот " << name << " долає висоту " << height << " м\n";
    }
};

class Obstacle {
protected:
    string name;

public:
    Obstacle(string name) : name(name) {}

    virtual void overcome(Participant& p) = 0;

    virtual ~Obstacle() {}
};

class RunningTrack : public Obstacle {
private:
    int length;

public:
    RunningTrack(int length)
        : Obstacle("Бігова доріжка"), length(length) {
    }

    void overcome(Participant& p) override {
        if (!p.isActive()) return;

        if (p.canRun(length)) {
            p.run(length);
            cout << "Учасник[" << p.getName()
                << "] пройшов перешкоду[" << name
                << "] на дистанції[" << length << "]\n";
        }
        else {
            cout << "Учасник[" << p.getName()
                << "] не пройшов перешкоду[" << name
                << "] на дистанції[" << length
                << "]. Пройдено[" << p.getName() << " вибув]\n";
            p.deactivate();
        }
    }
};

class Wall : public Obstacle {
private:
    int height;

public:
    Wall(int height)
        : Obstacle("Стіна"), height(height) {
    }

    void overcome(Participant& p) override {
        if (!p.isActive()) return;

        if (p.canJump(height)) {
            p.jump(height);
            cout << "Учасник[" << p.getName()
                << "] пройшов перешкоду[" << name
                << "] на висоті[" << height << "]\n";
        }
        else {
            cout << "Учасник[" << p.getName()
                << "] не пройшов перешкоду[" << name
                << "] на висоті[" << height
                << "]. Пройдено[" << p.getName() << " вибув]\n";
            p.deactivate();
        }
    }
};

int main() {

    vector<unique_ptr<Participant>> participants;
    participants.push_back(make_unique<Human>("Іван", 500, 2));
    participants.push_back(make_unique<Cat>("Барсік", 300, 3));
    participants.push_back(make_unique<Robot>("R2D2", 1000, 1));

    vector<unique_ptr<Obstacle>> obstacles;
    obstacles.push_back(make_unique<RunningTrack>(400));
    obstacles.push_back(make_unique<Wall>(2));
    obstacles.push_back(make_unique<RunningTrack>(800));
    obstacles.push_back(make_unique<Wall>(3));

    for (auto& p : participants) {
        for (auto& o : obstacles) {
            o->overcome(*p);
        }
        cout << "---------------------\n";
    }

    return 0;
}