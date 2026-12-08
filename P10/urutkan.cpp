// Menyusun isi larik dari nilai paling besar (selection sort): pada tiap posisi i dari kiri,
// cari indeks nilai terbesar di sisa larik (mulai dari i), lalu tukar dengan isi di i.
// Dua larik sejajar (siswa dan skor) ditukar bersamaan agar pasangan siswa dan skornya tetap selaras.
// Hal ini menjawab refleksi Pertemuan 6: tanpa larik, urutan data tidak dapat dicetak ulang secara terurut.
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int indeksLarikTertinggi(const double skorLarik[], int awal, int ukuran);
void tukarPecahan(double& x, double& y);
void tukarKata(string& x, string& y);
void urutkanLarikMenurun(string siswaLarik[], double skorLarik[], int ukuran);
void cetakLarik(const string siswaLarik[], const double skorLarik[], int ukuran);

int main() {
    const int UKURAN = 5;
    string siswaLarik[UKURAN] = {"Siti", "Budi", "Rina", "Dewi", "Eko"};
    double skorLarik[UKURAN] = {83.975, 67.75, 49.5, 90, 71};
    cout << fixed << setprecision(2);

    cout << "Data awal:\n";
    cetakLarik(siswaLarik, skorLarik, UKURAN);

    urutkanLarikMenurun(siswaLarik, skorLarik, UKURAN);

    cout << "\nData setelah diurutkan:\n";
    cetakLarik(siswaLarik, skorLarik, UKURAN);
    return 0;
}

// Mirip fungsi pencarian indeks terbesar sebelumnya,
// namun penelusuran dimulai dari posisi awal pada larik.
int indeksLarikTertinggi(const double skorLarik[], int awal, int ukuran) {
    int idxMax = awal;
    for (int i = awal + 1; i < ukuran; i++) {
        if (skorLarik[i] > skorLarik[idxMax]) {
            idxMax = i;
        }
    }
    return idxMax;
}

// Konsep pertukaran dari Pertemuan 9; tiap kotak larik berlaku seperti variabel biasa
// sehingga bisa dikirim sebagai referensi.
void tukarPecahan(double& x, double& y) {
    double cadangan = x;
    x = y;
    y = cadangan;
}

void tukarKata(string& x, string& y) {
    string cadangan = x;
    x = y;
    y = cadangan;
}

void urutkanLarikMenurun(string siswaLarik[], double skorLarik[], int ukuran) {
    for (int i = 0; i < ukuran - 1; i++) {      // kotak larik terakhir otomatis berada di posisinya
        int idxMax = indeksLarikTertinggi(skorLarik, i, ukuran);
        if (idxMax != i) {
            tukarPecahan(skorLarik[i], skorLarik[idxMax]);
            tukarKata(siswaLarik[i], siswaLarik[idxMax]); // siswa berpindah mengikuti skornya
        }
        cout << "  langkah " << i + 1 << ": ";
        for (int idx = 0; idx < ukuran; idx++) {
            cout << siswaLarik[idx] << " ";
        }
        cout << "\n";
    }
}

void cetakLarik(const string siswaLarik[], const double skorLarik[], int ukuran) {
    for (int i = 0; i < ukuran; i++) {
        cout << "  [" << i << "] " << left << setw(6) << siswaLarik[i]
             << right << setw(7) << skorLarik[i] << "\n";
    }
}