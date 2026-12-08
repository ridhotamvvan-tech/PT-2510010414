// Penggunaan larik sebagai parameter fungsi. Ada dua informasi yang selalu disertakan: nama larik
// dan banyaknya elemen, sebab fungsi tidak dapat mengetahui sendiri panjang larik yang diterimanya.
// Larik TIDAK diduplikasi saat dilewatkan ke fungsi: fungsi langsung mengolah larik milik pemanggil.
// Tambahkan const di depan tipe apabila fungsi hanya membaca, agar compiler memastikan aturan tersebut.
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

double rerata(const double nilai[], int jumlah);
int indeksTerbesar(const double nilai[], int jumlah);
int cariNama(const string nama[], int jumlah, string dicari);
void naikkanSemua(double nilai[], int jumlah, double tambah);
void cetakSemua(const string nama[], const double nilai[], int jumlah);

int main() {
    const int JUMLAH = 5;
    string nama[JUMLAH] = {"Siti", "Budi", "Rina", "Dewi", "Eko"};
    double nilai[JUMLAH] = {83.975, 67.75, 49.5, 90, 71};
    cout << fixed << setprecision(2);

    cetakSemua(nama, nilai, JUMLAH);            // berikan nama larik saja, tanpa tanda []
    cout << "Rata-rata : " << rerata(nilai, JUMLAH) << "\n";

    int terbesar = indeksTerbesar(nilai, JUMLAH);
    cout << "Tertinggi : " << nama[terbesar] << " (" << nilai[terbesar] << ")\n";

    int posisi = cariNama(nama, JUMLAH, "Dewi");
    if (posisi == -1) {
        cout << "Dewi tidak ketemu\n";
    } else {
        cout << "Dewi berada di indeks " << posisi << ", nilainya " << nilai[posisi] << "\n";
    }
    cout << "Cari Andi : " << cariNama(nama, JUMLAH, "Andi") << " (menandakan tidak ditemukan)\n\n";

    naikkanSemua(nilai, JUMLAH, 5);             // memodifikasi larik milik main
    cout << "Sesudah naikkanSemua 5:\n";
    cetakSemua(nama, nilai, JUMLAH);
    cout << "Rata-rata : " << rerata(nilai, JUMLAH) << "\n";
    return 0;
}

// const: menandakan fungsi hanya melakukan pembacaan;
// percobaan mengubah nilai[i] = ... di sini akan ditolak compiler.
double rerata(const double nilai[], int jumlah) {
    double total = 0;
    for (int i = 0; i < jumlah; i++) {
        total += nilai[i];
    }
    return total / jumlah;
}

// Mengembalikan POSISI INDEKS elemen tertinggi, bukan nilainya, agar pemanggil dapat
// mengakses nama[indeks] juga.
int indeksTerbesar(const double nilai[], int jumlah) {
    int terbesar = 0;
    for (int i = 1; i < jumlah; i++) {
        if (nilai[i] > nilai[terbesar]) {
            terbesar = i;
        }
    }
    return terbesar;
}

// Pencarian sekuensial: langsung keluar dan mengembalikan indeks saat cocok; -1 bila hingga akhir tidak ada.
int cariNama(const string nama[], int jumlah, string dicari) {
    for (int i = 0; i < jumlah; i++) {
        if (nama[i] == dicari) {
            return i;
        }
    }
    return -1;
}

// Tanpa const: fungsi ini memang mengubah isi larik, dan hasilnya berdampak pada larik di pemanggil.
void naikkanSemua(double nilai[], int jumlah, double tambah) {
    for (int i = 0; i < jumlah; i++) {
        nilai[i] += tambah;
    }
}

void cetakSemua(const string nama[], const double nilai[], int jumlah) {
    for (int i = 0; i < jumlah; i++) {
        cout << "  [" << i << "] " << left << setw(6) << nama[i]
             << right << setw(7) << nilai[i] << "\n";
    }
}