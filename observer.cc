export module observer;
import <vector>;

export class Subject;

export class Observer {
  public:
    virtual void notify(Subject &s) = 0;
    virtual ~Observer() = default;
};

export class Subject {
    std::vector<Observer *> observers;

  public:
    void attach(Observer *o);
    void detach(Observer *o);
    void notifyObservers();
    virtual ~Subject() = default;
};
