// Meno a priezvisko: Andrej Macko

#include <iostream>
#include <limits>
#include <string>

using namespace std;

class TranslationTrie {
private:
    struct TrieNode {
        TrieNode* deti[26];
        int jeSlovo;
        string preklad;
    };

    TrieNode* koren;

    TrieNode* vytvorVrchol() {
        TrieNode* vrchol = new TrieNode;
        vrchol->jeSlovo = 0;
        vrchol->preklad = "";

        for (int i = 0; i < 26; i++) {
            vrchol->deti[i] = nullptr;
        }

        return vrchol;
    }

    bool jePlatneSlovo(const string& slovo) const {
        if (slovo.length() == 0) {
            return false;
        }

        for (int i = 0; i < static_cast<int>(slovo.length()); i++) {
            if (slovo[i] < 'a' || slovo[i] > 'z') {
                return false;
            }
        }

        return true;
    }

    bool maDeti(TrieNode* vrchol) const {
        for (int i = 0; i < 26; i++) {
            if (vrchol->deti[i] != nullptr) {
                return true;
            }
        }

        return false;
    }

    TrieNode* najdiVrchol(const string& anglickeSlovo) const {
        if (!jePlatneSlovo(anglickeSlovo)) {
            return nullptr;
        }

        TrieNode* aktualny = koren;

        for (int i = 0; i < static_cast<int>(anglickeSlovo.length()); i++) {
            int index = anglickeSlovo[i] - 'a';

            if (aktualny->deti[index] == nullptr) {
                return nullptr;
            }

            aktualny = aktualny->deti[index];
        }

        return aktualny;
    }

    bool zmazRekurzivne(TrieNode*& vrchol, const string& slovo, int pozicia) {
        if (vrchol == nullptr) {
            return false;
        }

        if (pozicia == static_cast<int>(slovo.length())) {
            if (vrchol->jeSlovo == 0) {
                return false;
            }

            vrchol->jeSlovo = 0;
            vrchol->preklad = "";

            if (!maDeti(vrchol)) {
                delete vrchol;
                vrchol = nullptr;
                return true;
            }

            return false;
        }

        int index = slovo[pozicia] - 'a';
        zmazRekurzivne(vrchol->deti[index], slovo, pozicia + 1);

        if (vrchol->jeSlovo == 0 && !maDeti(vrchol)) {
            delete vrchol;
            vrchol = nullptr;
            return true;
        }

        return false;
    }

    void vypisRekurzivne(TrieNode* vrchol, string aktualneSlovo) const {
        if (vrchol == nullptr) {
            return;
        }

        if (vrchol->jeSlovo == 1) {
            cout << aktualneSlovo << " - " << vrchol->preklad << endl;
        }

        for (int i = 0; i < 26; i++) {
            if (vrchol->deti[i] != nullptr) {
                char pismeno = static_cast<char>('a' + i);
                vypisRekurzivne(vrchol->deti[i], aktualneSlovo + pismeno);
            }
        }
    }

    void uvolniRekurzivne(TrieNode*& vrchol) {
        if (vrchol == nullptr) {
            return;
        }

        for (int i = 0; i < 26; i++) {
            uvolniRekurzivne(vrchol->deti[i]);
        }

        delete vrchol;
        vrchol = nullptr;
    }

public:
    TranslationTrie() {
        koren = vytvorVrchol();
    }

    ~TranslationTrie() {
        uvolniRekurzivne(koren);
    }

    void insert(const string& anglickeSlovo, const string& slovenskyPreklad) {
        if (!jePlatneSlovo(anglickeSlovo)) {
            cout << "Anglicke slovo musi obsahovat iba male pismena a-z." << endl;
            return;
        }

        TrieNode* aktualny = koren;

        for (int i = 0; i < static_cast<int>(anglickeSlovo.length()); i++) {
            int index = anglickeSlovo[i] - 'a';

            if (aktualny->deti[index] == nullptr) {
                aktualny->deti[index] = vytvorVrchol();
            }

            aktualny = aktualny->deti[index];
        }

        aktualny->jeSlovo = 1;
        aktualny->preklad = slovenskyPreklad;
    }

    void search(const string& anglickeSlovo) const {
        TrieNode* vrchol = najdiVrchol(anglickeSlovo);

        if (vrchol != nullptr && vrchol->jeSlovo == 1) {
            cout << vrchol->preklad << endl;
        } else {
            cout << "Anglicke slovo sa v slovniku nenaslo." << endl;
        }
    }

    void remove(const string& anglickeSlovo) {
        if (!jePlatneSlovo(anglickeSlovo)) {
            return;
        }

        int index = anglickeSlovo[0] - 'a';
        zmazRekurzivne(koren->deti[index], anglickeSlovo, 1);
    }

    void display() const {
        vypisRekurzivne(koren, "");
    }
};

// Vyprazdni chybny vstup z konzoly.
void vycistiVstup() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    TranslationTrie slovnik;
    int volba;
    string anglickeSlovo;
    string slovenskyPreklad;

    do {
        cout << endl;
        cout << "1 - Vlozenie alebo aktualizacia prekladu" << endl;
        cout << "2 - Vyhladanie prekladu" << endl;
        cout << "3 - Zmazanie slova" << endl;
        cout << "4 - Vypis slovnika" << endl;
        cout << "0 - Koniec" << endl;
        cout << "Zadajte volbu: ";

        if (!(cin >> volba)) {
            cout << "Neplatna volba." << endl;
            vycistiVstup();
            continue;
        }

        if (volba == 1) {
            cout << "Zadajte anglicke slovo: ";
            cin >> anglickeSlovo;
            cout << "Zadajte slovensky preklad: ";
            cin >> slovenskyPreklad;
            slovnik.insert(anglickeSlovo, slovenskyPreklad);
        } else if (volba == 2) {
            cout << "Zadajte anglicke slovo: ";
            cin >> anglickeSlovo;
            slovnik.search(anglickeSlovo);
        } else if (volba == 3) {
            cout << "Zadajte anglicke slovo: ";
            cin >> anglickeSlovo;
            slovnik.remove(anglickeSlovo);
        } else if (volba == 4) {
            slovnik.display();
        } else if (volba != 0) {
            cout << "Neplatna volba." << endl;
        }
    } while (volba != 0);

    return 0;
}
