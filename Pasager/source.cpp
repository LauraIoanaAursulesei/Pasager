#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;
enum TipPasager {ECONOMY, BUSINESS, FIRSTCLASS};

class Pasager {
private:
	const int idPasager;
	static int nrPasageri;
	string nume;
	float pretBilet;
	char* rand;
	TipPasager tipPasager;
	int nrBagaje;
	string* bagaje;
public:
	Pasager() :idPasager(nrPasageri++) {
		nume = "Necunoscut";
		pretBilet = 0;
		rand = nullptr;
		tipPasager = ECONOMY;
		nrBagaje = 0;
		bagaje = nullptr;
	}

	Pasager(string nume, float pretBilet, const char* rand, TipPasager tipPasager, int nrBagaje, string* bagaje) :idPasager(nrPasageri++) {
		this->nume = nume;
		this->pretBilet = pretBilet;
		if (rand != nullptr) {
			this->rand = new char[strlen(rand) + 1];
			strcpy(this->rand, rand);
		}
		this->tipPasager = tipPasager;
		this->nrBagaje = nrBagaje;
		if (bagaje != nullptr) {
			this->bagaje = new string[nrBagaje];
			for (int i = 0; i < nrBagaje; i++) {
				this->bagaje[i] = bagaje[i];
			}
		}
	}

	Pasager(const Pasager& p) :idPasager(nrPasageri++) {
		this->nume = p.nume;
		this->pretBilet = p.pretBilet;
		if (p.rand != nullptr) {
			this->rand = new char[strlen(p.rand) + 1];
			strcpy(this->rand, p.rand);
		}
		this->tipPasager = p.tipPasager;
		this->nrBagaje = p.nrBagaje;
		if (p.bagaje != nullptr) {
			this->bagaje = new string[p.nrBagaje];
			for (int i = 0; i < p.nrBagaje; i++) {
				this->bagaje[i] = p.bagaje[i];
			}
		}
	}

	Pasager& operator=(const Pasager& p) {
		if (this != &p) {
			if (this->rand != nullptr) {
				delete[] rand;
				this->rand = nullptr;
			}
			if (this->bagaje != nullptr) {
				delete[] bagaje;
				this->bagaje = nullptr;
			}
			this->nume = p.nume;
			this->pretBilet = p.pretBilet;
			if (p.rand != nullptr) {
				this->rand = new char[strlen(p.rand) + 1];
				strcpy(this->rand, p.rand);
			}
			this->tipPasager = p.tipPasager;
			this->nrBagaje = p.nrBagaje;
			if (p.bagaje != nullptr) {
				this->bagaje = new string[p.nrBagaje];
				for (int i = 0; i < p.nrBagaje; i++) {
					this->bagaje[i] = p.bagaje[i];
				}
			}
		}
		return *this;
	}

	~Pasager () {
		if (this->rand != nullptr) {
			delete[] rand;
		}
		if (this->bagaje != nullptr) {
			delete[] bagaje;
		}
	}

	char* getRand() {
		return rand;
	}

	void setRand(const char* randNou) {
		if (strcmp(this->rand, randNou) == 0) {
			throw new exception("Randuri identice");
		}
		else {
			if (this->rand != nullptr) {
				delete[] rand;
				this->rand = nullptr;
			}
			this->rand = new char[strlen(randNou) + 1];
			strcpy(this->rand, randNou);
		}
	}

	friend ostream& operator<<(ostream& out, const Pasager& p) {
		out << p.idPasager << endl;
		out << p.nrPasageri << endl;
		out << p.nume << endl;
		out << p.pretBilet << endl;
		if (p.rand != nullptr) {
			out << p.rand << endl;
		}
		out << p.tipPasager << endl;
		out << p.nrBagaje << endl;
		if (p.bagaje != nullptr) {
			for (int i = 0; i < p.nrBagaje; i++) {
				out << p.bagaje[i] << " ";
			}
			out << endl;
		}
		return out;
	}

	Pasager& operator+=(float valoare) {
		pretBilet += valoare*pretBilet;
		return *this;
	}

	Pasager operator+(string bagajNou) {
		string* copie = new string[nrBagaje + 1];
		for (int i = 0; i < nrBagaje; i++) {
			copie[i] = bagaje[i];
		}
		copie[nrBagaje] = bagajNou;
		delete[] bagaje;
		bagaje = copie;
		nrBagaje++;
		return *this;
	}

	string& operator[](int index) {
		if(index >= 0 && index < nrBagaje) {
			return this->bagaje[index];
		}
		else {
			throw exception("Index invalid");
		}
	}

	int getNrBagaje() {
		return nrBagaje;
	}

	string* getBagaje() {
		string* copie = new string[nrBagaje];
		for (int i = 0; i < nrBagaje; i++) {
			copie[i] = bagaje[i];
		}
		return copie;
	}

	void setBagaje(int nrNouBagaje, string* bagajeNoi) {
		if (this->bagaje != nullptr) {
			delete[] bagaje;
			this->bagaje = nullptr;
		}
		this->nrBagaje = nrNouBagaje;
		this->bagaje = new string[nrNouBagaje];
		for (int i = 0; i < nrNouBagaje; i++) {
			this->bagaje[i] = bagajeNoi[i];
		}
	}

	float getPretBilet() {
		return pretBilet;
	}

	void setPretBilet(float pretNouBilet) {
		this->pretBilet = pretNouBilet;
	}
};

int Pasager::nrPasageri = 0;

int main() {
	Pasager p1;
	cout << p1 << endl;
	cout << "===============" << endl;

	string bagaje[] = { "Geanta de mana", "Bagaj de cala" };
	Pasager p2("Costandache Tudoreanu", 105.4, "12B", BUSINESS, 2, bagaje);
	cout << p2 << endl;
	cout << "===============" << endl;

	Pasager p3(p2);
	cout << p3 << endl;
	cout << "===============" << endl;

	Pasager p4 = p3;
	cout << p4 << endl;
	cout << "===============" << endl;

	cout << p2.getRand() << endl;
	p2.setRand("13C");
	cout << p2.getRand() << endl;
	cout << "===============" << endl;
	cout << p2 << endl;
	cout << "===============" << endl;

	cout << p2.getNrBagaje() << endl;
	string* bagaje2 = p2.getBagaje();
	for (int i = 0; i < p2.getNrBagaje(); i++) {
		cout << bagaje2[i] << " ";
	}
	cout << endl;
	delete[] bagaje2;

	string bagaje3[] = { "Sacosa", "Geanta de mana", "Bagaj de cala" };

	p2.setBagaje(3, bagaje3);
	cout << p2 << endl;
	cout << "===============" << endl;

	cout << p2.getPretBilet() << endl;
	p2.setPretBilet(254.9);
	cout << p2.getPretBilet() << endl;
	cout << "===============" << endl;

	p2 += 0.1;
	cout << p2.getPretBilet() << endl;
	cout << "===============" << endl;

	p2 = p2 + "Poseta";
	cout << p2 << endl;
	cout << "===============" << endl;

	try {
		cout << p2[4] << endl;
	}
	catch (const exception& e){
		cout << e.what() << endl;
	}
}