#include <iostream>
#include <string>
using namespace std;

class Configuration {
private:
    string cheminFichier;
    string utilisateur;
    string motDePasse;
    static Configuration* instance;

    Configuration(string chemin = "config.txt",
                  string user = "admin",
                  string pass = "1234")
        : cheminFichier(chemin), utilisateur(user), motDePasse(pass) {}

    Configuration(const Configuration&) = delete;
    Configuration& operator=(const Configuration&) = delete;

public:
    static Configuration* getInstance() {
        if (instance == nullptr)
            instance = new Configuration();
        return instance;
    }

    void afficherParametres() const {
        cout << "Chemin : " << cheminFichier << endl;
        cout << "Utilisateur : " << utilisateur << endl;
        cout << "Mot de passe : " << motDePasse << endl;
    }
};

Configuration* Configuration::instance = nullptr;

int main() {
    Configuration* c = Configuration::getInstance();
    c->afficherParametres();
    return 0;
}

