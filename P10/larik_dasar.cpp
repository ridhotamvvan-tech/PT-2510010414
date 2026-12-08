// Larik (array): satu penamaan untuk kumpulan data bertipe sama. Tiap elemen diakses lewat indeks,
// dengan penomoran mulai dari 0: elemen awal nilai[0], elemen paling akhir nilai[JUMLAH - 1].
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main() {
    const int JUMLAH = 5;                       // panjang larik wajib berupa konstanta
    string nama[JUMLAH] = {"Siti", "Budi", "Rina", "Dewi", "Eko"};
    double nilai[JUMLAH] = {83.975, 67.75, 49.5, 90, 71};
    int hadir[JUMLAH] = {};                     // {} menandakan seluruh elemen diinisialisasi 0

    cout << "Elemen awal : " << nama[0] << " " << nilai[0] << "\n";
    cout << "Elemen akhir: " << nama[JUMLAH - 1] << " " << nilai[JUMLAH - 1] << "\n";

    nilai[2] = 55;                              // mengganti isi pada satu elemen tertentu
    cout << "Sesudah diganti: " << nama[2] << " " << nilai[2] << "\n\n";

    for (int i = 0; i < JUMLAH; i++) {          // start dari 0, selesai sebelum mencapai JUMLAH
        cout << "Absensi " << nama[i] << " (dari 16): ";
        cin >> hadir[i];                        // menyimpan input langsung ke posisi ke-i
    }

    double total = 0;
    cout << "\nIndeks  Nama     Nilai  Hadir\n";
    for (int i = 0; i < JUMLAH; i++) {
        cout << setw(6) << i << "  " << left << setw(6) << nama[i]
             << right << setw(7) << nilai[i] << setw(7) << hadir[i] << "\n";
        total += nilai[i];
    }
    cout << "Rerata nilai: " << total / JUMLAH << "\n";
    return 0;
}