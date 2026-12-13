// Praktikum Rekursi: struktur mengikuti modul Pertemuan 11. Bagian main dan daftar menu sudah siap;
// bacaAngka, hitungFaktorial, dan totalDeret sudah dibuat sebagai acuan. Empat fungsi sisanya
// telah diisi menggunakan base case dan recursive case agar tidak ada lagi peringatan unused parameter.
#include <iostream>
#include <string>

using namespace std;

int bacaAngka(string teks, int minBatas, int maksBatas);
int hitungFaktorial(int angka);
int totalDeret(int angka);
int hitungPangkat(int pokok, int eksponen);
bool cekPalindrom(string teks, int awal, int akhir);
void menaraHanoi(int jumlahCakram, char asal, char tujuan, char perantara, int& jumlahLangkah);
int pencarianBiner(const int data[], int awal, int akhir, int target);

int main() {
    const int UKURAN = 8;
    int daftarAngka[UKURAN] = {3, 8, 15, 21, 27, 34, 42, 50};

    int menu = 0;
    do {
        cout << "\n=== Praktikum Rekursi ===\n";
        cout << "1. Faktorial dan jumlah deret\n";
        cout << "2. Perpangkatan\n";
        cout << "3. Cek palindrom\n";
        cout << "4. Simulasi Menara Hanoi\n";
        cout << "5. Cari data (Biner)\n";
        cout << "0. Keluar\n";
        menu = bacaAngka("Pilih menu", 0, 5);

        switch (menu) {
            case 1: {
                int angka = bacaAngka("Masukkan nilai n (0 hingga 12)", 0, 12);
                cout << angka << "! = " << hitungFaktorial(angka) << ", 1 + ... + " << angka << " = " << totalDeret(angka) << "\n";
                break;
            }
            case 2: {
                int pokok = bacaAngka("Bilangan pokok (1 hingga 9)", 1, 9);
                int eksponen = bacaAngka("Nilai pangkat (0 hingga 9)", 0, 9);
                cout << pokok << "^" << eksponen << " = " << hitungPangkat(pokok, eksponen) << "\n";
                break;
            }
            case 3: {
                string teks;
                cout << "Masukkan kata (tanpa spasi): ";
                cin >> teks;
                if (cekPalindrom(teks, 0, teks.length() - 1)) {
                    cout << teks << " merupakan palindrom\n";
                } else {
                    cout << teks << " bukan merupakan palindrom\n";
                }
                break;
            }
            case 4: {
                int jumlahCakram = bacaAngka("Jumlah cakram (1 hingga 8)", 1, 8);
                int jumlahLangkah = 0;
                menaraHanoi(jumlahCakram, 'A', 'C', 'B', jumlahLangkah);
                cout << "Keseluruhan " << jumlahLangkah << " langkah\n";
                break;
            }
            case 5: {
                cout << "Isi array terurut: ";
                for (int idx = 0; idx < UKURAN; idx++) {
                    cout << daftarAngka[idx] << " ";
                }
                cout << "\n";
                int target = bacaAngka("Nilai yang ingin dicari", 0, 99);
                int lokasi = pencarianBiner(daftarAngka, 0, UKURAN - 1, target);
                if (lokasi == -1) {
                    cout << target << " tidak ditemukan\n";
                } else {
                    cout << target << " ditemukan pada indeks " << lokasi << "\n";
                }
                break;
            }
            default:
                cout << "Terima kasih, program selesai.\n";
        }
    } while (menu != 0);
    return 0;
}

int bacaAngka(string teks, int minBatas, int maksBatas) {
    int nilai = 0;
    cout << teks << ": ";
    cin >> nilai;
    while (cin.fail() || nilai < minBatas || nilai > maksBatas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input wajib angka bulat " << minBatas << " hingga " << maksBatas << ". " << teks << ": ";
        cin >> nilai;
    }
    return nilai;
}

// Dua contoh referensi: menerapkan pola base case diikuti recursive case.
int hitungFaktorial(int angka) {
    if (angka <= 1) {
        return 1;
    }
    return angka * hitungFaktorial(angka - 1);
}

int totalDeret(int angka) {
    if (angka == 0) {
        return 0;
    }
    return angka + totalDeret(angka - 1);
}

// Bagian 1: Perpangkatan
int hitungPangkat(int pokok, int eksponen) {
    if (eksponen == 0) {
        return 1;
    }

    int subHasil = hitungPangkat(pokok, eksponen - 1);
    return subHasil * pokok;
}

// Bagian 2: Pengecekan Palindrom
bool cekPalindrom(string teks, int awal, int akhir) {
    if (awal >= akhir) {
        return true;
    }

    if (teks[awal] != teks[akhir]) {
        return false;
    }

    int indeksKiriBaru = awal + 1;
    int indeksKananBaru = akhir - 1;

    return cekPalindrom(teks, indeksKiriBaru, indeksKananBaru);
}

// Bagian 3: Menara Hanoi
void menaraHanoi(int jumlahCakram, char asal, char tujuan, char perantara, int& jumlahLangkah) {
    if (jumlahCakram == 0) {
        return;
    }

    menaraHanoi(jumlahCakram - 1, asal, perantara, tujuan, jumlahLangkah);

    jumlahLangkah = jumlahLangkah + 1;

    cout << "Langkah ke-" << jumlahLangkah
         << ": Geser Cakram " << jumlahCakram
         << " dari tiang " << asal << " ke tiang " << tujuan << "\n";

    menaraHanoi(jumlahCakram - 1, perantara, tujuan, asal, jumlahLangkah);
}

// Bagian 4: Pencarian Biner
int pencarianBiner(const int data[], int awal, int akhir, int target) {
    if (awal > akhir) {
        return -1;
    }

    int titikTengah = (awal + akhir) / 2;

    if (data[titikTengah] == target) {
        return titikTengah;
    }

    if (target < data[titikTengah]) {
        return pencarianBiner(data, awal, titikTengah - 1, target);
    }

    return pencarianBiner(data, titikTengah + 1, akhir, target);
}