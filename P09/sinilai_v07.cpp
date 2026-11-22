#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// Konstanta bobot penilaian (tetap aman sebagai konstanta global)
constexpr double BOBOT_KEHADIRAN = 0.10;
constexpr double BOBOT_MINGGUAN = 0.45;
constexpr double BOBOT_UTS = 0.25;
constexpr double BOBOT_UAS = 0.20;

int bacaJumlah();
string bacaNama();
double bacaKomponen(const string& label);
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas);
string hurufMutu(double nilai_akhir);
void cetakBaris(const string& nama, double nilai_akhir, const string& huruf, bool lulus);
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e);
void cetakSebaran(int a, int b, int c, int d, int e);

int main() {
    cout << "=== SiNilai v0.7 ===\n";
    int jumlah_mahasiswa = bacaJumlah();
    cout << fixed << setprecision(2);

    double total_nilai = 0.0;
    int jumlah_lulus = 0;
    int jumlah_a = 0, jumlah_b = 0, jumlah_c = 0, jumlah_d = 0, jumlah_e = 0;
    double nilai_tertinggi = -1.0;
    string nama_tertinggi;

    int urutan = 1;
    while (urutan <= jumlah_mahasiswa) {
        string nama;
        string npm;
        double kehadiran = 0.0;
        double mingguan = 0.0;
        double uts = 0.0;
        double uas = 0.0;

        cout << "\n--- Mahasiswa ke-" << urutan << " dari " << jumlah_mahasiswa << " ---\n";
        bacaData(nama, npm, kehadiran, mingguan, uts, uas);

        double nilai_akhir = hitungNilaiAkhir(kehadiran, mingguan, uts, uas);
        string huruf = hurufMutu(nilai_akhir);
        bool lulus = (nilai_akhir >= 60.0);

        cetakBaris(nama, nilai_akhir, huruf, lulus);

        total_nilai += nilai_akhir;
        jumlah_lulus += lulus ? 1 : 0;

        perbaruiPenghitung(huruf[0], jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

        if (nilai_akhir > nilai_tertinggi) {
            nilai_tertinggi = nilai_akhir;
            nama_tertinggi = nama;
        }

        urutan++;
    }

    int belum_lulus = jumlah_mahasiswa - jumlah_lulus;
    double rata_rata = total_nilai / jumlah_mahasiswa;

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : " << belum_lulus << "\n";
    cout << "Rata-rata kelas  : " << rata_rata << "\n";
    cout << "Tertinggi        : " << nama_tertinggi << " (" << nilai_tertinggi << ")\n";

    cetakSebaran(jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    return 0;
}

int bacaJumlah() {
    int jumlah = 0;
    cout << "Jumlah mahasiswa (paling sedikit 1): ";

    while (!(cin >> jumlah) || jumlah < 1) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat paling sedikit 1. Coba lagi: ";
    }

    cin.ignore(1000, '\n');
    return jumlah;
}

string bacaNama() {
    string nama;
    bool valid = false;

    while (!valid) {
        cout << "Nama mahasiswa: ";
        getline(cin, nama);

        bool hanya_spasi = true;
        bool memuat_angka = false;

        for (size_t idx = 0; idx < nama.size(); idx++) {
            unsigned char karakter = static_cast<unsigned char>(nama[idx]);
            if (!isspace(karakter)) {
                hanya_spasi = false;
            }
            if (isdigit(karakter)) {
                memuat_angka = true;
            }
        }

        if (hanya_spasi) {
            cout << "Nama tidak boleh kosong. Coba lagi.\n";
        } else if (memuat_angka) {
            cout << "Nama tidak boleh mengandung angka. Coba lagi.\n";
        } else {
            valid = true;
        }
    }

    bool diawal_kata = true;
    for (char& ch : nama) {
        unsigned char karakter = static_cast<unsigned char>(ch);
        if (isspace(karakter)) {
            diawal_kata = true;
        } else if (diawal_kata) {
            ch = static_cast<char>(toupper(karakter));
            diawal_kata = false;
        } else {
            ch = static_cast<char>(tolower(karakter));
        }
    }

    return nama;
}

double bacaKomponen(const string& label) {
    double nilai = 0.0;
    cout << label << ": ";

    while (!(cin >> nilai) || nilai < 0.0 || nilai > 100.0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka 0 sampai 100. " << label << ": ";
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
    double skor_kehadiran = kehadiran * BOBOT_KEHADIRAN;
    double skor_mingguan = mingguan * BOBOT_MINGGUAN;
    double skor_uts = uts * BOBOT_UTS;
    double skor_uas = uas * BOBOT_UAS;

    return skor_kehadiran + skor_mingguan + skor_uts + skor_uas;
}

string hurufMutu(double nilai_akhir) {
    if (nilai_akhir >= 80.0) return "A";
    if (nilai_akhir >= 75.0) return "B+";
    if (nilai_akhir >= 70.0) return "B";
    if (nilai_akhir >= 65.0) return "C+";
    if (nilai_akhir >= 60.0) return "C";
    if (nilai_akhir >= 40.0) return "D";
    return "E";
}

void cetakBaris(const string& nama, double nilai_akhir, const string& huruf, bool lulus) {
    cout << "  " << left << setw(20) << nama
         << right << setw(7) << nilai_akhir
         << "  " << left << setw(3) << huruf;

    cout << (lulus ? "Lulus\n" : "Belum lulus\n");
}

void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e) {
    switch (awal) {
        case 'A':
            ++a;
            break;
        case 'B':
            ++b;
            break;
        case 'C':
            ++c;
            break;
        case 'D':
            ++d;
            break;
        default:
            ++e;
            break;
    }
}

void cetakSebaran(int a, int b, int c, int d, int e) {
    cout << "\nSebaran huruf mutu:\n";

    const char kategori[5] = {'A', 'B', 'C', 'D', 'E'};
    const int frekuensi[5] = {a, b, c, d, e};

    for (int baris = 0; baris < 5; baris++) {
        cout << kategori[baris] << " | ";
        cout << string(frekuensi[baris], '#');
        cout << " " << frekuensi[baris] << "\n";
    }
}