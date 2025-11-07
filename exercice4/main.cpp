#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class StrategieTri {
public:
    virtual void trier(vector<string>& v) const = 0;
    virtual ~StrategieTri() {}
};

class TriCroissant : public StrategieTri {
public:
    void trier(vector<string>& v) const override {
        sort(v.begin(), v.end());
    }
};

class TriDecroissant : public StrategieTri {
public:
    void trier(vector<string>& v) const override {
        sort(v.begin(), v.end(), greater<string>());
    }
};

class TriParLongueur : public StrategieTri {
public:
    void trier(vector<string>& v) const override {
        sort(v.begin(), v.end(), [](const string& a, const string& b){
            return a.size() < b.size();
        });
    }
};

class GestionnaireTri {
private:
    const StrategieTri* strategie;
public:
    GestionnaireTri(const StrategieTri* s) : strategie(s) {}

    void setStrategie(const StrategieTri* s) {
        strategie = s;
    }

    void appliquer(vector<string>& v) const {
        strategie->trier(v);
    }
};

int main() {
    vector<string> mots = {"orange", "kiwi", "banane", "fraise"};

    TriCroissant croissant;
    TriDecroissant decroissant;
    TriParLongueur longueur;

    GestionnaireTri gestion(&croissant);

    gestion.appliquer(mots);
    for (auto& m : mots) cout << m << " ";
    cout << endl;

    gestion.setStrategie(&decroissant);
    gestion.appliquer(mots);
    for (auto& m : mots) cout << m << " ";
    cout << endl;

    gestion.setStrategie(&longueur);
    gestion.appliquer(mots);
    for (auto& m : mots) cout << m << " ";
    cout << endl;

    return 0;
}
