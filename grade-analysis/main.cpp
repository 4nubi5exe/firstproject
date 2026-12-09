// Grade Analysis | Introducere in programare
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;
using Note = vector<int>;
constexpr int MAX_STUDENTI = 100;
constexpr int PRAG = 5;

int citesteInt(const string& mesaj, int minim, int maxim) {
    string linie;
    while (true) {
        cout << mesaj;
        if (!getline(cin, linie)) throw runtime_error("Intrare inchisa.");
        istringstream flux(linie);
        int valoare;
        char rest;
        if (flux >> valoare && !(flux >> rest) && valoare >= minim && valoare <= maxim)
            return valoare;
        cout << "Introduceti un numar intreg intre " << minim << " si " << maxim << ".\n";
    }
}

Note citesteGrupa() {
    int n = citesteInt("Numar de studenti: ", 1, MAX_STUDENTI);
    Note note;
    for (int i = 1; i <= n; ++i)
        note.push_back(citesteInt("Nota " + to_string(i) + ": ", 1, 10));
    return note;
}

void afiseaza(const Note& note) {
    if (note.empty()) cout << "(niciuna)";
    for (size_t i = 0; i < note.size(); ++i) {
        if (i > 0) cout << ' ';
        cout << note[i];
    }
    cout << '\n';
}

int suma(const Note& note) {
    int total = 0;
    for (int nota : note) total += nota;
    return total;
}

double media(const Note& note) {
    return static_cast<double>(suma(note)) / note.size();
}

int maxim(const Note& note) {
    int rezultat = note.front();
    for (int nota : note)
        if (nota > rezultat) rezultat = nota;
    return rezultat;
}

int minim(const Note& note) {
    int rezultat = note.front();
    for (int nota : note)
        if (nota < rezultat) rezultat = nota;
    return rezultat;
}

int promovati(const Note& note) {
    int numar = 0;
    for (int nota : note)
        if (nota >= PRAG) ++numar;
    return numar;
}

int sumaPromovate(const Note& note) {
    int total = 0;
    for (int nota : note)
        if (nota >= PRAG) total += nota;
    return total;
}

int frecventa(const Note& note, int valoare) {
    int numar = 0;
    for (int nota : note)
        if (nota == valoare) ++numar;
    return numar;
}

int primaPozitie(const Note& note, int valoare) {
    for (size_t i = 0; i < note.size(); ++i)
        if (note[i] == valoare) return static_cast<int>(i + 1);
    return 0;
}

Note copie(const Note& note) {
    Note rezultat;
    for (int nota : note) rezultat.push_back(nota);
    return rezultat;
}

Note inversate(Note note) {
    for (size_t i = 0; i < note.size() / 2; ++i)
        swap(note[i], note[note.size() - 1 - i]);
    return note;
}

Note dupaParitate(const Note& note, int rest) {
    Note rezultat;
    for (int nota : note)
        if (nota % 2 == rest) rezultat.push_back(nota);
    return rezultat;
}

Note distincte(const Note& note) {
    bool vazuta[11] = {};
    Note rezultat;
    for (int nota : note) {
        if (vazuta[nota]) continue;
        rezultat.push_back(nota);
        vazuta[nota] = true;
    }
    return rezultat;
}

Note crescator(Note note) {
    // Bubble Sort: fiecare trecere fixeaza maximul portiunii ramase.
    for (size_t capat = note.size(); capat > 1; --capat) {
        bool schimb = false;
        for (size_t j = 1; j < capat; ++j) {
            if (note[j - 1] > note[j]) {
                swap(note[j - 1], note[j]);
                schimb = true;
            }
        }
        if (!schimb) break;
    }
    return note;
}

Note descrescator(Note note) {
    // Selection Sort: alegem maximul din sufix.
    for (size_t i = 0; i < note.size(); ++i) {
        size_t poz = i;
        for (size_t j = i + 1; j < note.size(); ++j)
            if (note[j] > note[poz]) poz = j;
        swap(note[i], note[poz]);
    }
    return note;
}

Note interclasare(const Note& a, const Note& b) {
    Note rezultat;
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] <= b[j]) rezultat.push_back(a[i++]);
        else rezultat.push_back(b[j++]);
    }
    while (i < a.size()) rezultat.push_back(a[i++]);
    while (j < b.size()) rezultat.push_back(b[j++]);
    return rezultat;
}

string calificativ(int nota) {
    if (nota >= PRAG) {
        if (nota == 10) return "Excelent";
        else if (nota >= 8) return "Foarte bine";
        return "Promovat";
    }
    return "Nepromovat";
}

void statistici(const Note& note) {
    cout << "Studenti: " << note.size() << "\nSuma: " << suma(note)
         << "\nMedia: " << media(note) << "\nMinim: " << minim(note)
         << "\nMaxim: " << maxim(note) << "\nPromovati: " << promovati(note)
         << "\nNepromovati: " << note.size() - promovati(note)
         << "\nNote de 10: " << frecventa(note, 10)
         << "\nSuma notelor promovate: " << sumaPromovate(note) << '\n';
    for (size_t i = 0; i < note.size(); ++i)
        cout << "Student " << i + 1 << ": " << note[i] << " - " << calificativ(note[i]) << '\n';
}

void meniu() {
    cout << "\nANALIZA NOTELOR\n1. Introducere grupa\n2. Afisare note si pozitii\n"
         << "3. Suma si media\n4. Maxim si minim\n5. Promovati si nepromovati\n"
         << "6. Cautare liniara\n7. Frecventa unei note\n8. Inversare\n"
         << "9. Sortare crescatoare\n10. Sortare descrescatoare\n11. Eliminare duplicate\n"
         << "12. Statistici si calificative\n13. Copiere\n14. Note pare si impare\n"
         << "15. Interclasare cu alta grupa\n0. Iesire\n";
}

int main() {
    cout << fixed << setprecision(2);
    Note note;
    int optiune;
    try {
        do {
            meniu();
            optiune = citesteInt("Optiune: ", 0, 15);
            if (optiune > 1 && note.empty()) {
                cout << "Introduceti mai intai grupa (optiunea 1).\n";
                continue;
            }
            switch (optiune) {
                case 0: cout << "Program incheiat.\n"; break;
                case 1: note = citesteGrupa(); break;
                case 2:
                    afiseaza(note);
                    for (size_t i = 0; i < note.size(); ++i)
                        cout << "Pozitia " << i + 1 << ": " << note[i] << '\n';
                    break;
                case 3: cout << "Suma: " << suma(note) << "\nMedia: " << media(note) << '\n'; break;
                case 4: cout << "Maxim: " << maxim(note) << "\nMinim: " << minim(note) << '\n'; break;
                case 5: cout << "Promovati: " << promovati(note) << "\nNepromovati: "
                             << note.size() - promovati(note) << '\n'; break;
                case 6: {
                    int poz = primaPozitie(note, citesteInt("Nota cautata: ", 1, 10));
                    if (poz) cout << "Prima pozitie: " << poz << '\n';
                    else cout << "Nota nu exista.\n";
                    break;
                }
                case 7: {
                    int tinta = citesteInt("Nota analizata: ", 1, 10);
                    cout << "Frecventa: " << frecventa(note, tinta) << '\n';
                    break;
                }
                case 8: afiseaza(inversate(note)); break;
                case 9: afiseaza(crescator(note)); break;
                case 10: afiseaza(descrescator(note)); break;
                case 11: afiseaza(distincte(note)); break;
                case 12: statistici(note); break;
                case 13: afiseaza(copie(note)); break;
                case 14: {
                    Note pare = dupaParitate(note, 0), impare = dupaParitate(note, 1);
                    cout << "Pare (" << pare.size() << "): "; afiseaza(pare);
                    cout << "Impare (" << impare.size() << "): "; afiseaza(impare);
                    break;
                }
                case 15: {
                    cout << "Introduceti a doua grupa.\n";
                    Note alta = citesteGrupa();
                    afiseaza(interclasare(crescator(note), crescator(alta)));
                    break;
                }
            }
        } while (optiune != 0);
    } catch (const runtime_error& eroare) {
        cout << eroare.what() << '\n';
    }
}
