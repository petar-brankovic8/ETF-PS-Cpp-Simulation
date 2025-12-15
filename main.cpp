#include <bits/stdc++.h>

using namespace std;

// P(A) = 3 * p * p * q
double izracunaj_pA(double p) {
    return 3 * p * p * (1 - p);
}

// Vraca broj popravljenih monitora = {0, 1, 2, 3}
int simuliraj_popravku(double p) {
    int broj_popravljenih_monitora = 0;

    // Simulacija popravke 3 monitora
    for (int i = 1; i <= 3; i++) {
        // Generisi slucajan broj = [0, 1]
        double x = (double)rand() / RAND_MAX;

        // Ako je slucajan broj manji ili jednak od p
        // monitor je popravljen
        if (x <= p) broj_popravljenih_monitora++;
    }

    return broj_popravljenih_monitora;
}

// Generise uzorak sa n serija popravka monitora
vector<int> generisi_uzorak(int n, double p) {
    // Inicijalizacija slucajnog uzorka
    vector<int> X(n);

    // Simulacija n serija
    for (int i = 0; i < n; i++) 
        X[i] = simuliraj_popravku(p);

    return X;
}

// Racunanje tackaste ocene nepoznatog parametra p
// za dati uzorak X metodom maksimalne verodostonojsti
double tackasta_ocena_p(vector<int> X) {
    int broj_serija = X.size();
    int sum_Xi = 0;
    for (int i = 0; i < broj_serija; i++)
        sum_Xi += X[i];
    return (double)sum_Xi / (3 * broj_serija);
}

// Racunanje intervala poverenja nepoznatog parametra p
// primenom Moavr-Laplasove teoreme
pair<double, double> interval_poverenja_p(double p_TO, int n) {
    double kvantil_97_5 = 1.96;
    double donja_granica = p_TO - kvantil_97_5 / sqrt(3*n) / 2;
    double gornja_granica = p_TO + kvantil_97_5 / sqrt(3*n) / 2;
    return make_pair(donja_granica, gornja_granica);
}

// Ispis izracunatih vrednosti
void ispisi_rezultate_uzorka(int i, double pA, vector<int> X, double p_TO, double pA_TO, pair<double, double> p_IP, pair<double, double> pA_IP) {
    cout << "----------------------------------------------------------\n\n";
    cout << i+1 << ". Uzorak: \n \n";
    cout << "\t- broj_serija = " << X.size() << '\n';
    cout << "\t- X = {";
    for (int j = 0; j < X.size(); j += 10) {
        for (int p = 0; p < 10; p++)
            cout << X[j + p] << ", ";
        cout << "\n\t\t   ";
    }
    cout << "}\n\n";

    cout << "\t- tackasta_ocena_p = " << p_TO << '\n';
    cout << "\t- tackasta_ocena_p(A) = " << pA_TO << "\n";
    cout << "\t- |p(A) - ocena_p(A)| = " << abs(pA - pA_TO) << "\n\n";

    cout << "\t- interval_poverenja_p = [" << p_IP.first << ", " << p_IP.second << "]\n";
    cout << "\t- interval_poverenja_p(A) = [" << pA_IP.first << ", " << pA_IP.second << "]\n";

    bool u_intervalu = (pA >= pA_IP.first && pA <= pA_IP.second);
    cout << "\t- p(A) " << (u_intervalu ? "JESTE" : "NIJE") << " u intervalu poverenja.\n\n";

}

int main() {
    // Racunanje verovatnoce dogadjaja A
    // za poznati parametar p = 0.9
    const double p = 0.9;
    const double pA = izracunaj_pA(p);
    cout << "Verovatnoca realizacije dogadjaja A za p = " << p;
    cout << ":\n\t- p(A) = " << pA << "\n\n";

    // n - broj serija u uzorku
    vector<int> n = {40, 50, 60, 70, 80};   
    const int broj_uzoraka = n.size();

    for (int i = 0; i < broj_uzoraka; i++) {
        // Generisanje uzorka
        vector<int> X = generisi_uzorak(n[i], p);

        // Racunanje tackaste ocene
        // nepoznatog parametra p i dogadjaja p(A)
        // metodom maksimalne verodostojnosti
        double p_TO = tackasta_ocena_p(X);
        double pA_TO = izracunaj_pA(p_TO);

        // Racunanje intervala poverenja
        // nepoznatog parametra p i dogadjaja p(A)
        // primenom Moavr-Laplasove teoreme
        pair<double, double> p_IP = interval_poverenja_p(p_TO, X.size());
        pair<double, double> pA_IP = {izracunaj_pA(p_IP.second),
                                      izracunaj_pA(p_IP.first)};

        // Ispisivanje izracunatih vrednosti
        ispisi_rezultate_uzorka(i, pA, X, p_TO, pA_TO, p_IP, pA_IP);
    }
    return 0;
}