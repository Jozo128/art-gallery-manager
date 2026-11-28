#include <iostream>
using namespace std;
#include <vector>
#include <map>
#include <algorithm>
#include <memory>
#include <sstream>
#include <string>

class Umjetnina {
protected:
	string naziv;
	int godina;
public:
	Umjetnina(string _naziv, int _godina) :naziv(_naziv), godina(_godina) {}
	virtual ~Umjetnina() {}
	virtual string vrsta()const = 0;
	virtual void ispisi()const {
		cout << naziv << "(" << godina << "), " << vrsta() + "\n";
	}
	string getNaziv() const { return naziv; }
	int getGodina() const { return godina; }
};
class Slika :public Umjetnina {
public: 
	Slika(string naziv, int godina) :Umjetnina(naziv, godina) {}
	string vrsta()const override { return "Slika"; }
};
class Skulptura :public Umjetnina {
public:
	Skulptura(string naziv, int godina) :Umjetnina(naziv, godina) {}
	string vrsta()const override { return "Skultura"; }
};
class DigitalniRad :public Umjetnina {
public:
	DigitalniRad(string naziv, int godina) :Umjetnina(naziv, godina) {}
	string vrsta()const override { return "Digitalni rad"; }
};
class Umjetnik {
public:
	string ime, zemlja;
	vector<string> stilovi;
	Umjetnik() = default;
	Umjetnik(const string& _ime, const string& _zemlja, const vector<string>& _stilovi) 
		: ime(_ime), zemlja(_zemlja), stilovi(_stilovi) {}
	void ispis() const{
		cout << "Umjetnik: " << ime << ", Zemlja: " << zemlja << "\nStilovi: ";
		for (int i = 0; i < stilovi.size(); i++) {
			cout << stilovi[i] << " ";
		}
	}
	string getIme()const { return ime; }
};
class Ocjena {
public: 
	int ocjene;
	string komentar;
	Ocjena(int _ocjene, string _komentar) {
		if (_ocjene < 1 || _ocjene > 5) {
			cout << "Ocjena van raspona!" << endl;
			ocjene = 1;
		}
		else {
			ocjene = _ocjene;
		}
		komentar = _komentar;
	}
	int getOcjena()const { return ocjene; }
	string getKomentar()const { return komentar; }
};
bool Usporedba(Umjetnina* a, Umjetnina* b) {
	return a->getGodina() < b->getGodina();
}
class Kolekcija {
public:
	vector<unique_ptr<Umjetnina>> umjetnine;
	map<string, Umjetnik> umjetnici;
	map<string, vector<Ocjena>> ocjene;

	void dodajUmjetninu(unique_ptr<Umjetnina> u) {
		umjetnine.push_back(move(u));
	}
	void ispisiUmjetnine() {
		for (auto& u : umjetnine) {
			u->ispisi();
		}
	}
	void azurirajUmjetninu(string& naziv) {
		for (auto& u : umjetnine) {
			if (u->getNaziv() == naziv) {
				cout << "Unesite naziv: ";
				string noviNaziv;
				getline(cin, noviNaziv);
				cout << "Unesite godinu: ";
				int novaGodina;
				cin >> novaGodina;
				cin.ignore();

				string vrsta = u->vrsta();
				u.reset();
				if (vrsta == "Slika") {
					u = unique_ptr<Umjetnina>(new Slika(noviNaziv, novaGodina));
				}
				else if (vrsta == "Skulptura") {
					u = unique_ptr<Umjetnina>(new Skulptura(noviNaziv, novaGodina));
				}
				else {
					u = unique_ptr<Umjetnina>(new DigitalniRad(noviNaziv, novaGodina));
				}
				return;
			}
		}
	}
	void obrisiUmjetninu(string& naziv) {
		for (auto it = umjetnine.begin(); it != umjetnine.end(); ) {
			if ((*it)->getNaziv() == naziv) {
				it = umjetnine.erase(it);
			}
			else {
				++it;
			}
		}
	}
	void dodajUmjetnika(const Umjetnik& u) {
		umjetnici[u.getIme()] = u;
	}
	void ispisiUmjetnika() {
		for (auto& u : umjetnici) {
			u.second.ispis();
		}
	}
	void dodajOcjenu(string& naziv, Ocjena& o) {
		ocjene[naziv].push_back(o);
	}
	void izvjestaj() {
		cout << "Broj umjetnina po vrsti:\n";
		map<string, int> brojPoVrsti;
		for (auto& u : umjetnine) {
			brojPoVrsti[u->vrsta()]++;
		}
		for (auto& p : brojPoVrsti) {
			cout << p.first << ": " << p.second << endl;
		}
		cout << "\nProsjecna ocjena\n";
		for (auto& par : ocjene) {
			const string& naziv = par.first;
			vector<Ocjena>& lista = par.second;
			//nema dijeljenja s 0
			if (lista.empty())continue;
			
			double suma = 0;
			for (auto& ocjena : lista) {
				suma += ocjena.getOcjena();
			}
			double prosjek = suma / lista.size();
			cout << naziv << ": " << prosjek << endl;
		}

		cout << "\nUmjetnine po godini:\n";
		vector<Umjetnina*> sortirano;
		for (auto& u : umjetnine) {
			sortirano.push_back(u.get());
		}
		sort(sortirano.begin(), sortirano.end(), Usporedba);
		for (auto& u : sortirano) {
			u->ispisi();
			cout << endl;
		}
	}
};
void osnovniEkran() {
	cout << "\n\n------------ Upravljanje kolekcijom umjetnina ------------" << endl;
	cout << "1) Dodaj novu umjetninu" << endl;
	cout << "2) Prikaz svih umjetnina" << endl;
	cout << "3) Azuriraj podatke o umjetnini" << endl;
	cout << "4) Obrisi umjetninu" << endl;
	cout << "5) Dodaj umjetnika ili prikazi podatke o umjetnicima" << endl;
	cout << "6) Dodaj ocjenu i komentar" << endl;
	cout << "7) Prikaz izvjestaja o kolekciji (sortirano)" << endl;
	cout << "0) Izlaz" << endl;
	cout << "-----------------------------------------------------------\n\n\n\n" << endl;
}

int main()
{
	Kolekcija kolekcija;
	int izbor;

	do {
		osnovniEkran();
		cin >> izbor;
		//da ne uhvati \n(enter)
		cin.ignore();

		switch (izbor) {
		case 1: {
			cout << "Unesite naziv djela: ";
			string naziv;
			getline(cin, naziv);
			cout << "Unesite vrstu (slika, skulptura, digitalni rad): ";
			string tip;
			getline(cin, tip);
			cout << "Unesite godinu: ";
			int godina;
			cin >> godina;
			cin.ignore();

			if (tip == "slika")
				kolekcija.dodajUmjetninu(unique_ptr<Umjetnina>(new Slika(naziv, godina)));
			else if (tip == "skulptura")
				kolekcija.dodajUmjetninu(unique_ptr<Umjetnina>(new Skulptura(naziv, godina)));
			else if (tip == "digitalni rad")
				kolekcija.dodajUmjetninu(unique_ptr<Umjetnina>(new DigitalniRad(naziv, godina)));
			else
				cout << "Ne postoji tip\n";
			break;
		}
		case 2:
			kolekcija.ispisiUmjetnine();
			break;
		case 3: {
			cout << "Unesite naziv umjetnine: ";
			string naziv;
			getline(cin, naziv);
			kolekcija.azurirajUmjetninu(naziv);
			break;
		}
		case 4: {
			cout << "Unesite naziv umjetnine za brisanje: ";
			string naziv;
			getline(cin, naziv);
			kolekcija.obrisiUmjetninu(naziv);
			break;
		}
		case 5: {
			cout << "1) Dodaj umjetnika\n2) Prikazi umjetnike\nIzbor: ";
			int izbor2;
			cin >> izbor2;
			cin.ignore();
			if (izbor2 == 1) {
				cout << "Unesite ime umjetnika: ";
				string ime;
				getline(cin, ime);
				cout << "Unesite zemlju: ";
				string zemlja;
				getline(cin, zemlja);
				cout << "Unesite stilove (odvojene razmakom): ";
				
				string linija;
				getline(cin, linija);
				vector<string> stilovi;
				istringstream iss(linija);
				string stil;
				while (iss >> stil) {
					stilovi.push_back(stil);
				}

				kolekcija.dodajUmjetnika(Umjetnik(ime, zemlja, stilovi));
			}
			else if (izbor2 == 2) {
				kolekcija.ispisiUmjetnika();
			}
			break;
		}
		case 6: {
			cout << "Unesite naziv umjetnine za ocjenu: ";
			string naziv;
			getline(cin, naziv);
			cout << "Unesite ocjenu (1-5): ";
			int ocjena;
			cin >> ocjena;
			cin.ignore();
			cout << "Unesite komentar: ";
			string komentar;
			getline(cin, komentar);
			break;
		}
		case 7:
			kolekcija.izvjestaj();
			break;
		case 0:
			cout << "Izlaz!\n";
			break;
		default:
			cout << "Krivi izbor, (0-7)\n";
		}
	}while (izbor != 0);

	return 0;
}
























































// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
