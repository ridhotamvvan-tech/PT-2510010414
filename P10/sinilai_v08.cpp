// SiNilai v0.8: seluruh data mahasiswa disimpan ke dalam larik, lalu diproses melalui fungsi
// berparameter larik. Fungsi-fungsi v0.7 digunakan apa adanya (bacaJumlah hanya ditambah batas
// atas MAKS). Fungsi main, prototipe, serta tukarAngka/tukarTeks sudah tersedia. Enam TODO adalah
// fungsi tambahan yang menerima larik. Sebelum seluruh TODO dilengkapi, baseline kelas memunculkan
// warning unused parameter; hal tersebut normal.
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;                            // kapasitas maksimal larik
const double BOBOT_KEHADIRAN = 0.10;
const double BOBOT_MINGGUAN = 0.45;
const double BOBOT_UTS = 0.25;
const double BOBOT_UAS = 0.20;

// Fungsi bawaan v0.7, dipakai apa adanya (bacaJumlah hanya ditambah batas atas MAKS)
int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas);
string hurufMutu(double nilai_akhir);
void cetakBaris(string nama, double nilai_akhir, string huruf, bool lulus);
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e);
void cetakSebaran(int a, int b, int c, int d, int e);

// Fungsi tambahan v0.8: menerima parameter larik
double rerataKelas(const double nilai_akhir[], int jumlah);
int hitungLulus(const double nilai_akhir[], int jumlah);
int indeksTertinggi(const double nilai_akhir[], int mulai, int jumlah);
void tukarAngka(double& a, double& b);
void tukarTeks(string& a, string& b);
void urutkanMenurun(string nama[], string npm[], double nilai_akhir[], string huruf[], int jumlah);
void cetakPeringkat(const string nama[], const string npm[], const double nilai_akhir[], const string huruf[], int jumlah);
void hitungSebaran(const string huruf[], int jumlah, int& a, int& b, int& c, int& d, int& e);

int main() {
    cout << "=== SiNilai v0.8 ===\n";
    int jumlah_mahasiswa = bacaJumlah();
    cout << fixed << setprecision(2);

    string nama[MAKS];                          // empat larik sejajar: indeks ke-i
    string npm[MAKS];                           // pada tiap larik merujuk ke mahasiswa yang sama
    double nilai_akhir[MAKS] = {};
    string huruf[MAKS];

    for (int i = 0; i < jumlah_mahasiswa; i++) {
        double kehadiran = 0;
        double mingguan = 0;
        double uts = 0;
        double uas = 0;

        cout << "\n--- Mahasiswa ke-" << i + 1 << " dari " << jumlah_mahasiswa << " ---\n";
        bacaData(nama[i], npm[i], kehadiran, mingguan, uts, uas);
        nilai_akhir[i] = hitungNilaiAkhir(kehadiran, mingguan, uts, uas);
        huruf[i] = hurufMutu(nilai_akhir[i]);
        cetakBaris(nama[i], nilai_akhir[i], huruf[i], nilai_akhir[i] >= 60);
    }

    urutkanMenurun(nama, npm, nilai_akhir, huruf, jumlah_mahasiswa);
    cetakPeringkat(nama, npm, nilai_akhir, huruf, jumlah_mahasiswa);

    int jumlah_lulus = hitungLulus(nilai_akhir, jumlah_mahasiswa);
    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;
    hitungSebaran(huruf, jumlah_mahasiswa, jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : " << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : " << rerataKelas(nilai_akhir, jumlah_mahasiswa) << "\n";
    cout << "Tertinggi        : " << nama[0] << " (" << nilai_akhir[0] << ")\n";  // telah terurut menurun
    cetakSebaran(jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);
    return 0;
}

// ---------- Fungsi v0.7 ----------

// Meminta input jumlah mahasiswa dari 1 hingga MAKS sampai valid, lalu membersihkan sisa baris.
int bacaJumlah() {
    int jumlah = 0;
    cout << "Jumlah mahasiswa (1 sampai " << MAKS << "): ";
    cin >> jumlah;
    while (cin.fail() || jumlah < 1 || jumlah > MAKS) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat 1 sampai " << MAKS << ". Coba lagi: ";
        cin >> jumlah;
    }
    cin.ignore(1000, '\n');
    return jumlah;
}

string bacaNama() {
    string nama;
    bool sah = false;
    do {
        cout << "Nama      : ";
        getline(cin, nama);
        int panjang = nama.length();
        bool ada_huruf = false;
        bool ada_angka = false;
        for (int k = 0; k < panjang; k++) {
            if (nama[k] != ' ') {
                ada_huruf = true;
            }
            if (isdigit(nama[k])) {
                ada_angka = true;
            }
        }
        if (!ada_huruf) {
            cout << "Nama tidak boleh kosong.\n";
        } else if (ada_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        } else {
            sah = true;
        }
    } while (!sah);

    int panjang = nama.length();
    bool awal_kata = true;
    for (int k = 0; k < panjang; k++) {
        if (nama[k] == ' ') {
            awal_kata = true;
        } else if (awal_kata) {
            nama[k] = toupper(nama[k]);
            awal_kata = false;
        } else {
            nama[k] = tolower(nama[k]);
        }
    }
    return nama;
}

double bacaKomponen(string label) {
    double nilai = 0;
    cout << label << ": ";
    cin >> nilai;
    while (cin.fail() || nilai < 0 || nilai > 100) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka 0 sampai 100. " << label << ": ";
        cin >> nilai;
    }
    return nilai;
}

void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas) {
    nama = bacaNama();
    cout << "NPM       : ";
    getline(cin, npm);
    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");
    cin.ignore(1000, '\n');
}

double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas) {
    return kehadiran * BOBOT_KEHADIRAN + mingguan * BOBOT_MINGGUAN + uts * BOBOT_UTS + uas * BOBOT_UAS;
}

string hurufMutu(double nilai_akhir) {
    if (nilai_akhir >= 80) {
        return "A";
    } else if (nilai_akhir >= 75) {
        return "B+";
    } else if (nilai_akhir >= 70) {
        return "B";
    } else if (nilai_akhir >= 65) {
        return "C+";
    } else if (nilai_akhir >= 60) {
        return "C";
    } else if (nilai_akhir >= 40) {
        return "D";
    }
    return "E";
}

void cetakBaris(string nama, double nilai_akhir, string huruf, bool lulus) {
    cout << "  " << left << setw(20) << nama << right << setw(7) << nilai_akhir
         << "  " << left << setw(3) << huruf;
    if (lulus) {
        cout << "Lulus\n";
    } else {
        cout << "Belum lulus\n";
    }
}

void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e) {
    switch (awal) {
        case 'A':
            a++;
            break;
        case 'B':
            b++;
            break;
        case 'C':
            c++;
            break;
        case 'D':
            d++;
            break;
        default:
            e++;
    }
}

void cetakSebaran(int a, int b, int c, int d, int e) {
    cout << "\nSebaran huruf mutu:\n";
    for (char huruf = 'A'; huruf <= 'E'; huruf++) {
        int banyak = 0;
        if (huruf == 'A') {
            banyak = a;
        } else if (huruf == 'B') {
            banyak = b;
        } else if (huruf == 'C') {
            banyak = c;
        } else if (huruf == 'D') {
            banyak = d;
        } else {
            banyak = e;
        }
        cout << huruf << " | ";
        for (int j = 1; j <= banyak; j++) {
            cout << "#";
        }
        cout << " " << banyak << "\n";
    }
}

// ---------- Fungsi tambahan v0.8 ----------

// TODO 1: totalkan nilai_akhir[0] hingga nilai_akhir[jumlah - 1], lalu hasilkan nilai rata-ratanya.
double rerataKelas(const double nilai_akhir[], int jumlah) {
    double akumulasi = 0;

    for (int i = 0; i < jumlah; i++) {
        akumulasi += nilai_akhir[i];
    }

    return akumulasi / jumlah;
}

// TODO 2: hitung banyaknya elemen yang memiliki nilai >= 60.
int hitungLulus(const double nilai_akhir[], int jumlah) {
    int banyak_lulus = 0;

    for (int i = 0; i < jumlah; i++) {
        if (nilai_akhir[i] >= 60) {
            banyak_lulus++;
        }
    }

    return banyak_lulus;
}

// TODO 3: cari dan kembalikan indeks elemen terbesar dari rentang mulai sampai jumlah - 1.
// Jika ada nilai kembar, utamakan yang muncul lebih awal seperti pada v0.7.
int indeksTertinggi(const double nilai_akhir[], int mulai, int jumlah) {
    int posisi_maks = mulai;

    for (int i = mulai + 1; i < jumlah; i++) {
        if (nilai_akhir[i] > nilai_akhir[posisi_maks]) {
            posisi_maks = i;
        }
    }

    return posisi_maks;
}

void tukarAngka(double& a, double& b) {
    double penyimpan = a;
    a = b;
    b = penyimpan;
}

void tukarTeks(string& a, string& b) {
    string penyimpan = a;
    a = b;
    b = penyimpan;
}

// TODO 4: pengurutan menurun memakai selection sort. Perhatikan: terdapat EMPAT larik sejajar
// yang harus ditukar bersama (nilai_akhir memakai tukarAngka; nama, npm, serta huruf memakai
// tukarTeks).
void urutkanMenurun(string nama[], string npm[], double nilai_akhir[], string huruf[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        int posisi_maks = indeksTertinggi(nilai_akhir, i, jumlah);

        tukarAngka(nilai_akhir[i], nilai_akhir[posisi_maks]);
        tukarTeks(nama[i], nama[posisi_maks]);
        tukarTeks(npm[i], npm[posisi_maks]);
        tukarTeks(huruf[i], huruf[posisi_maks]);
    }
}

// TODO 5: tampilkan header "=== Peringkat Kelas ===" (diawali satu baris kosong), lalu cetak tiap
// mahasiswa per baris: nomor urut rata kanan lebar 2, titik, NPM, nama rata kiri lebar 20, nilai
// akhir rata kanan lebar 7, dan huruf mutu.
void cetakPeringkat(const string nama[], const string npm[], const double nilai_akhir[], const string huruf[], int jumlah) {
    cout << "\n=== Peringkat Kelas ===\n";

    for (int i = 0; i < jumlah; i++) {
        cout << right << setw(2) << i + 1 << ". "
             << npm[i] << "  "
             << left << setw(20) << nama[i]
             << right << setw(7) << nilai_akhir[i]
             << "  " << huruf[i] << "\n";
    }
}

// TODO 6: untuk tiap indeks, panggil perbaruiPenghitung(huruf[i][0], a, b, c, d, e)
// agar kelima variabel penghitung di main ikut ter-update.
void hitungSebaran(const string huruf[], int jumlah, int& a, int& b, int& c, int& d, int& e) {
    for (int i = 0; i < jumlah; i++) {
        perbaruiPenghitung(huruf[i][0], a, b, c, d, e);
    }
}