// Compiler TIDAK memeriksa batas larik. Indeks di luar rentang 0 sampai JUMLAH - 1 tetap dapat
// dikompilasi, namun mengakses memori di luar jatahnya: nilainya bisa acak/sampah, atau program
// berhenti mendadak tanpa peringatan. Pengecekan batas menjadi tanggung jawab pemrogram: validasi
// indeks sebelum digunakan.
#include <iostream>

using namespace std;

int main() {
    const int JUMLAH = 3;
    int nilai[JUMLAH] = {70, 80, 90};

    cout << "nilai[0] = " << nilai[0] << "\n";
    cout << "nilai[2] = " << nilai[2] << "\n";
    cout << "nilai[3] = " << nilai[3] << "   <- melampaui batas, nilainya acak/sampah\n";
    cout << "nilai[7] = " << nilai[7] << "   <- melampaui batas, nilainya acak/sampah\n\n";

    int indeks = 0;
    cout << "Masukkan indeks yang mau dicek (0 sampai " << JUMLAH - 1 << "): ";
    cin >> indeks;
    if (indeks < 0 || indeks >= JUMLAH) {       // validasi batas: ditangani sendiri, bukan compiler
        cout << "Indeks " << indeks << " berada di luar batas larik.\n";
    } else {
        cout << "nilai[" << indeks << "] = " << nilai[indeks] << "\n";
    }
    return 0;
}