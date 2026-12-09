#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

enum class Rejim { PLEYLIST, BITTA, TAKRORLAMASLIK };   // 1-joy: sinfdan oldin

class Pleylist {
    vector<string> treklar;
    int joriy = -1;
    mt19937 rng{42};
    Rejim rejim = Rejim::PLEYLIST;                       // 2-joy: private

public:
    void rejimOzgartir(Rejim r) { rejim = r; }           // 3-joy: public

    void qosh(const string& nom) {
        treklar.push_back(nom);
        if (joriy == -1) joriy = 0;
    }

    void korsat() const {
        if (treklar.empty()) { cout << "Pleylist bo'sh\n"; return; }
        for (int i = 0; i < (int)treklar.size(); i++)
            cout << (i == joriy ? "> " : "  ") << treklar[i] << "\n";
    }

    void keyingi() {                                     // 4-joy: eskisi o'rniga
        if (treklar.empty()) return;
        if (rejim == Rejim::BITTA) return;
        if (rejim == Rejim::TAKRORLAMASLIK && joriy == (int)treklar.size() - 1) {
            cout << "Pleylist tugadi\n";
            return;
        }
        joriy = (joriy + 1) % treklar.size();
    }

    void oldingi() {
        if (treklar.empty()) return;
        joriy = (joriy + treklar.size() - 1) % treklar.size();
    }

    void ochir(const string& nom) {
        auto it = find(treklar.begin(), treklar.end(), nom);
        if (it == treklar.end()) { cout << "Topilmadi\n"; return; }

        int idx = it - treklar.begin();
        treklar.erase(it);

        if (treklar.empty())      joriy = -1;
        else if (idx < joriy)     joriy--;
        else if (idx == joriy && joriy == (int)treklar.size()) joriy = 0;
    }

    void aralashtir() {
        if (treklar.size() < 2) return;
        string hozirgi = treklar[joriy];

        for (int i = (int)treklar.size() - 1; i > 0; i--) {
            int j = rng() % (i + 1);
            swap(treklar[i], treklar[j]);
        }

        joriy = find(treklar.begin(), treklar.end(), hozirgi) - treklar.begin();
    }
};

int main() {
    Pleylist p;
    string buyruq, nom;
    cout << "Buyruqlar: qosh, ochir, keyingi, oldingi, aralashtir, rejim, korsat, chiqish\n";

    while (cin >> buyruq && buyruq != "chiqish") {
        if (buyruq == "qosh")            { cin >> nom; p.qosh(nom); }
        else if (buyruq == "ochir")      { cin >> nom; p.ochir(nom); }
        else if (buyruq == "keyingi")    p.keyingi();
        else if (buyruq == "oldingi")    p.oldingi();
        else if (buyruq == "aralashtir") p.aralashtir();
        else if (buyruq == "rejim") {
            int r; cin >> r;
            if (r == 1) p.rejimOzgartir(Rejim::PLEYLIST);
            else if (r == 2) p.rejimOzgartir(Rejim::BITTA);
            else if (r == 3) p.rejimOzgartir(Rejim::TAKRORLAMASLIK);
            else { cout << "Rejim: 1, 2 yoki 3\n"; continue; }
        }
        else if (buyruq == "korsat")     { }
        else { cout << "Noma'lum buyruq\n"; continue; }
        p.korsat();
    }
    return 0;
}