#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Observateur {
public:
    virtual void mettreAJour(float t, float h, float p) = 0;
    virtual ~Observateur() {}
};

class StationMeteo {
private:
    vector<Observateur*> observateurs;
    float temperature;
    float humidite;
    float pression;
public:
    void ajouterObservateur(Observateur* o) {
        observateurs.push_back(o);
    }

    void supprimerObservateur(Observateur* o) {
        observateurs.erase(remove(observateurs.begin(), observateurs.end(), o), observateurs.end());
    }

    void setMesures(float t, float h, float p) {
        temperature = t;
        humidite = h;
        pression = p;
        notifier();
    }

    void notifier() {
        for (auto o : observateurs)
            o->mettreAJour(temperature, humidite, pression);
    }
};

class AffichageTemperature : public Observateur {
public:
    void mettreAJour(float t, float, float) override {
        cout << "Temperature: " << t << endl;
    }
};

class AffichageHumidite : public Observateur {
public:
    void mettreAJour(float, float h, float) override {
        cout << "Humidite: " << h << endl;
    }
};

class AffichagePression : public Observateur {
public:
    void mettreAJour(float, float, float p) override {
        cout << "Pression: " << p << endl;
    }
};

int main() {
    StationMeteo station;

    AffichageTemperature a1;
    AffichageHumidite a2;
    AffichagePression a3;

    station.ajouterObservateur(&a1);
    station.ajouterObservateur(&a2);
    station.ajouterObservateur(&a3);

    station.setMesures(20.0f, 65.0f, 1013.0f);

    return 0;
}
