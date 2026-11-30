module observer;
import <vector>;

void Subject::attach(Observer *o) {
    observers.push_back(o);
}

void Subject::detach(Observer *o) {
    std::erase(observers, o);
}

void Subject::notifyObservers() {
    for (Observer *o : observers) o->notify(*this);
}
