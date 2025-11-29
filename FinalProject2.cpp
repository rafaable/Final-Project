#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <limits>
using namespace std;

const int max_nama = 16;
const int max_data = 500;

struct Expense {
    int tanggal;
    char nama[100];
    char kategori[5];
    char kebutuhan[20];
    int nominal;
    Expense *next;
};

Expense *head = NULL;
int jumlahData = 0;

// Variabel global
int bulan, tahun;
int anggaranAwal, kos;
int saldoGlobal;
int budgetMakan, budgetTransport, budgetPendidikan, budgetKos, budgetDarurat, budgetJajan;

// ===========================  PROTOTYPE  =============================

// utility
void clearBuffer();
bool validKategori(char x);
void getKebutuhan(char code, char out[]);
bool cekBatasTanggal(int tgl, int bln, int thn);
bool stringContainsInsensitive(const char *text, const char *key);

// data handling
void insertEnd(Expense *baru);
void tampilkanSemua();
void hitungBudget();

// menu
void menuTambah();
void menuCari();
void menuEdit();

// fitur pencarian
void cariNama();
void cariTanggal();


// ======================== MAIN ==========================
int main() {
    cout << "Selamat datang di Expense Tracker!\n";
    cout << "Setiap pengeluaran yang kamu catat hari ini adalah langkah kecil menuju kondisi finansial yang lebih sehat.\n";
    cout << "Ayo mulai kelola pengeluaranmu dengan lebih bijak!\n";
    cout << "———————————————————————————————————\n\n";

    cout << "Masukkan data Anda sebelum memulai\n";
    cout << "Input Nama Anda\t\t: ";
    
    char namaUser[100];
    cin.getline(namaUser, 100);

    cout << "Input Bulan (1-12)\t: ";
    if(!(cin >> bulan) || bulan < 1 || bulan > 12) {
        cout << "Error! Masukkan input berupa angka 1 hingga 12\n";
        return 0;
    }

    cout << "Input Tahun\t\t: ";
    cin >> tahun;

    cout << "Input Anggaran awal\t: ";
    cin >> anggaranAwal;

    cout << "Harga kos+listrik\t: ";
    cin >> kos;

    if(kos > anggaranAwal/2) {
        cout << "Budget kos tidak bisa melebihi 50% anggaran awal!\n";
        return 0;
    }

    hitungBudget();

    // ----------------- MENU UTAMA -----------------
    while(true) {
        cout << "\n============== MENU ==============\n";
        cout << "1. Tambah Pengeluaran\n";
        cout << "2. Hapus Pengeluaran\n";
        cout << "3. Tampilkan Semua Pengeluaran\n";
        cout << "4. Sorting Pengeluaran\n";
        cout << "5. Cari / Filter Pengeluaran\n";
        cout << "6. Hitung Total Pengeluaran\n";
        cout << "7. Simpan Data ke File TXT\n";
        cout << "8. Hapus Data Duplikat\n";
        cout << "9. Edit Pengeluaran\n";
        cout << "10. Clear All Data\n";
        cout << "0. Keluar\n";
        cout << "=================================\n";
        cout << "Pilih menu : ";

        int pilMenu;
        cin >> pilMenu;
        clearBuffer();

        switch(pilMenu) {
            case 1: menuTambah(); break;
            case 3: tampilkanSemua(); break;
            case 5: menuCari(); break;
            case 9: menuEdit(); break;
            case 0: return 0;
            default: cout << "Pilihan tidak tersedia!\n";
        }
    }

    return 0;
}


// ===================== DEFINISI FUNGSI ==================

// --------------------------------------------------------
void clearBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// --------------------------------------------------------
bool validKategori(char x) {
    return x=='M' || x=='T' || x=='P' || x=='K' || x=='D' || x=='J';
}

// --------------------------------------------------------
void getKebutuhan(char code, char out[]) {
    if(code=='M') strcpy(out, "Makan minum");
    else if(code=='T') strcpy(out, "Transportasi");
    else if(code=='P') strcpy(out, "Pendidikan");
    else if(code=='K') strcpy(out, "Kebutuhan kos");
    else if(code=='D') strcpy(out, "Dana darurat");
    else if(code=='J') strcpy(out, "Jajan & lain-lain");
}

// --------------------------------------------------------
bool cekBatasTanggal(int tgl, int bln, int thn) {
    int maxT = 31;
    if(bln==2) {
        if(thn % 4 == 0) maxT = 29;
        else maxT = 28;
    } else if(bln==4 || bln==6 || bln==9 || bln==11) {
        maxT = 30;
    }
    return (tgl >= 1 && tgl <= maxT);
}

// --------------------------------------------------------
void insertEnd(Expense *baru) {
    baru->next = NULL;
    if(head == NULL) {
        head = baru;
        return;
    }
    Expense *temp = head;
    while(temp->next != NULL) temp = temp->next;
    temp->next = baru;
}

// --------------------------------------------------------
void tampilkanSemua() {
    Expense *tmp = head;
    int i=1;

    cout << "\nData ke | "
         << setw(8) << "Tanggal" << " | "
         << setw(17) << "Nama Pengeluaran" << " | "
         << setw(14) << "Kategori" << " | "
         << setw(10) << "Nominal\n";

    while(tmp != NULL) {
        cout << setw(7) << i << " | "
             << setw(8) << tmp->tanggal << " | "
             << setw(17) << tmp->nama << " | "
             << setw(14) << tmp->kebutuhan << " | "
             << setw(10) << tmp->nominal << "\n";

        tmp = tmp->next;
        i++;
    }
}

// --------------------------------------------------------
void hitungBudget() {
    int bersih = anggaranAwal - kos;

    budgetMakan      = bersih * 50 / 100;
    budgetTransport  = bersih * 10 / 100;
    budgetPendidikan = bersih * 10 / 100;
    budgetKos        = bersih * 10 / 100;
    budgetDarurat    = bersih * 10 / 100;
    budgetJajan      = bersih * 10 / 100;

    saldoGlobal = bersih;
}

// --------------------------------------------------------
bool stringContainsInsensitive(const char *text, const char *key) {
    char t[200], k[200];
    strcpy(t, text);
    strcpy(k, key);

    for(int i=0; t[i]; i++) t[i] = tolower(t[i]);
    for(int i=0; k[i]; i++) k[i] = tolower(k[i]);

    return strstr(t, k) != NULL;
}

// ===================== MENU TAMBAH =======================
void menuTambah() {
    while(true) {

        if(jumlahData >= max_data) {
            cout << "Batas input telah tercapai!\n";
            return;
        }

        cout << "\n=== Tambahkan Pengeluaran ===\n";
        cout << "Saldo tersisa             : " << saldoGlobal << "\n";
        cout << "Sisa uang makan & minum   : " << budgetMakan << "\n";
        cout << "Sisa uang untuk lain lain : " << (saldoGlobal - budgetMakan) << "\n\n";

        cout << "Kode kategori (M/T/P/K/D/J): ";
        char kode[5];
        cin >> kode;
        clearBuffer();

        if(strlen(kode) != 1 || !validKategori(kode[0])) {
            cout << "Kode kategori tidak tersedia! Silakan melihat list di atas.\n";
            continue;
        }

        int tgl;
        cout << "Tanggal : ";
        if(!(cin >> tgl)) {
            cout << "Input tidak dalam format angka!\n";
            clearBuffer();
            continue;
        }
        clearBuffer();
        if(!cekBatasTanggal(tgl, bulan, tahun)) {
            cout << "Input tidak dalam format angka atau melebihi batas tanggal di bulan tersebut, berikan input yang sesuai!\n";
            continue;
        }

        // NAMA
        char nama[100];
        cout << "Nama pengeluaran : ";
        cin.getline(nama, 100);

        if(strlen(nama) > 15) {
            cout << "Nama pengeluaran melebihi 15 karakter!\n";
            continue;
        }

        int nominal;
        cout << "Nominal (Rp) : ";
        if(!(cin >> nominal)) {
            cout << "Nominal harus berupa angka!\n";
            clearBuffer();
            continue;
        }
        clearBuffer();

        // VALIDASI budget
        char c = kode[0];

        if(c=='M' && nominal > budgetMakan) {
            cout << "Pengeluaran melebihi batas budget makan!\n";
            continue;
        }
        if(c=='J' && nominal > budgetJajan) {
            cout << "Pengeluaran melebihi batas budget jajan!\n";
            continue;
        }
        if(nominal > saldoGlobal) {
            cout << "Pengeluaran melebihi saldo global!\n";
            continue;
        }

        // CREATE NODE
        Expense *baru = (Expense*) malloc(sizeof(Expense));
        baru->tanggal = tgl;
        strcpy(baru->nama, nama);
        baru->nominal = nominal;
        baru->kategori[0] = c;
        baru->kategori[1] = '\0';
        getKebutuhan(c, baru->kebutuhan);

        insertEnd(baru);
        jumlahData++;

        // UPDATE SALDO
        saldoGlobal -= nominal;
        if(c=='M') budgetMakan -= nominal;
        if(c=='J') budgetJajan -= nominal;

        cout << "Data berhasil ditambahkan!\n";
        cout << "Sisa saldo sekarang: " << saldoGlobal << "\n";

        cout << "\nIngin menambahkan pengeluaran lain?\n";
        cout << "1. Ya\n2. Tidak\nMasukkan pilihanmu : ";

        int pil;
        cin >> pil;
        clearBuffer();

        if(pil == 1) continue;
        else if(pil == 2) return;
        else {
            cout << "Angka yang dipilih tidak tersedia!\n";
            return;
        }
    }
}

// ===================== MENU CARI ========================
void menuCari() {
    while(true) {
        cout << "\n=== Cari / Filter Pengeluaran ===\n";
        cout << "1. Pencarian berdasarkan nama\n";
        cout << "2. Pencarian berdasarkan tanggal\n";
        cout << "Pilih kode pencarian : ";

        int pil;
        cin >> pil;
        clearBuffer();

        if(pil == 1) cariNama();
        else if(pil == 2) cariTanggal();
        else {
            cout << "Kode yang Anda pilih tidak tersedia!\n";
            continue;
        }

        cout << "\nIngin melakukan pencarian lain?\n";
        cout << "1. Ya\n2. Tidak\nMasukkan pilihanmu : ";
        cin >> pil;
        clearBuffer();

        if(pil == 1) continue;
        else if(pil == 2) return;
        else cout << "Angka yang dipilih tidak tersedia!\n";
        return;
    }
}

// --------------------------------------------------------
void cariNama() {
    cout << "\nCari berdasarkan nama\n";
    char key[100];

    cout << "Masukkan nama yang dicari : ";
    cin.getline(key, 100);

    if(strlen(key) > 15) {
        cout << "Nama pengeluaran melebihi 15 karakter!\n";
        return;
    }

    Expense *tmp = head;
    int idx = 1;
    bool found = false;

    cout << "\nData ke | "
         << setw(8) << "Tanggal" << " | "
         << setw(17) << "Nama Pengeluaran" << " | "
         << setw(14) << "Kategori" << " | "
         << setw(10) << "Nominal\n";

    while(tmp != NULL) {
        if(stringContainsInsensitive(tmp->nama, key)) {
            found = true;
            cout << setw(7) << idx << " | "
                 << setw(8) << tmp->tanggal << " | "
                 << setw(17) << tmp->nama << " | "
                 << setw(14) << tmp->kebutuhan << " | "
                 << setw(10) << tmp->nominal << "\n";
        }
        tmp = tmp->next;
        idx++;
    }

    if(!found) cout << "Hasil tidak ditemukan!\n";
}

// --------------------------------------------------------
void cariTanggal() {
    cout << "\nCari berdasarkan tanggal\n";
    int tgl;

    cout << "Masukkan tanggal : ";
    if(!(cin >> tgl)) {
        cout << "Input tidak dalam format angka!\n";
        clearBuffer();
        return;
    }
    clearBuffer();

    if(!cekBatasTanggal(tgl, bulan, tahun)) {
        cout << "Input tidak dalam format angka atau melebihi batas tanggal di bulan tersebut!\n";
        return;
    }

    Expense *tmp = head;
    int idx = 1;
    bool found = false;

    cout << "\nData ke | "
         << setw(8) << "Tanggal" << " | "
         << setw(17) << "Nama Pengeluaran" << " | "
         << setw(14) << "Kategori" << " | "
         << setw(10) << "Nominal\n";

    while(tmp != NULL) {
        if(tmp->tanggal == tgl) {
            found = true;
            cout << setw(7) << idx << " | "
                 << setw(8) << tmp->tanggal << " | "
                 << setw(17) << tmp->nama << " | "
                 << setw(14) << tmp->kebutuhan << " | "
                 << setw(10) << tmp->nominal << "\n";
        }
        tmp = tmp->next;
        idx++;
    }

    if(!found) cout << "Hasil tidak ditemukan!\n";
}

// ========================================================
// ======================= MENU EDIT ======================
// ========================================================
void menuEdit() {
    while(true) {
        if(head == NULL) {
            cout << "Tidak ada data!\n";
            return;
        }

        cout << "\n=== EDIT PENGELUARAN ===\n";
        cout << "Ubah data ke : ";

        int nomor;
        if(!(cin >> nomor)) {
            cout << "Input harus angka!\n";
            clearBuffer();
            continue;
        }
        clearBuffer();

        if(nomor < 1 || nomor > jumlahData) {
            cout << "Data tidak tersedia!\n";
            continue;
        }

        // TEMUKAN DATA
        Expense *tmp = head;
        int idx = 1;
        while(idx < nomor) {
            tmp = tmp->next;
            idx++;
        }

        cout << "\nData saat ini:\n";
        cout << "Tanggal: " << tmp->tanggal
             << " | Nama: " << tmp->nama
             << " | Kategori: " << tmp->kebutuhan
             << " | Nominal: " << tmp->nominal << "\n";

        int oldNominal = tmp->nominal;
        char oldKategori = tmp->kategori[0];

        // -------------------- UBAH TANGGAL --------------------
        int tgl;
        cout << "Ubah tanggal : ";
        if(!(cin >> tgl)) {
            cout << "Input tidak dalam format angka!\n";
            clearBuffer();
            continue;
        }
        clearBuffer();
        if(!cekBatasTanggal(tgl, bulan, tahun)) {
            cout << "Input tanggal tidak valid!\n";
            continue;
        }

        // -------------------- UBAH KATEGORI --------------------
        char kode[5];
        cout << "Ubah kode kategori : ";
        cin >> kode;
        clearBuffer();

        if(strlen(kode)!=1 || !validKategori(kode[0])) {
            cout << "Kode kategori tidak tersedia!\n";
            continue;
        }

        // -------------------- UBAH NAMA ------------------------
        char namaBaru[100];
        cout << "Ubah nama pengeluaran : ";
        cin.getline(namaBaru, 100);

        if(strlen(namaBaru) > 15) {
            cout << "Nama pengeluaran melebihi 15 karakter!\n";
            continue;
        }

        // -------------------- UBAH NOMINAL ---------------------
        int nominalBaru;
        cout << "Ubah nominal : ";
        if(!(cin >> nominalBaru)) {
            cout << "Nominal harus berupa angka!\n";
            clearBuffer();
            continue;
        }
        clearBuffer();

        // Validasi budget baru
        char katBaru = kode[0];
        int selisih = nominalBaru - oldNominal;

        if(katBaru=='M' && selisih > budgetMakan) {
            cout << "Pengeluaran baru melebihi batas budget makan!\n";
            continue;
        }
        if(katBaru=='J' && selisih > budgetJajan) {
            cout << "Pengeluaran baru melebihi batas budget jajan!\n";
            continue;
        }
        if(selisih > saldoGlobal) {
            cout << "Pengeluaran baru melebihi saldo global!\n";
            continue;
        }

        // ------------------- KONFIRMASI ------------------------
        cout << "\nApakah Anda yakin ingin menyimpan perubahan? (1 = Ya / 2 = Tidak)\n";
        cout << "Pilihan : ";

        int pil;
        cin >> pil;
        clearBuffer();

        if(pil == 2) {
            cout << "Perubahan dibatalkan.\n";
            return;
        }
        if(pil != 1) {
            cout << "Pilihan tidak tersedia!\n";
            return;
        }

        // ------------------- APPLY PERUBAHAN --------------------
        tmp->tanggal = tgl;
        strcpy(tmp->nama, namaBaru);
        tmp->nominal = nominalBaru;
        tmp->kategori[0] = katBaru;
        tmp->kategori[1] = '\0';
        getKebutuhan(katBaru, tmp->kebutuhan);

        saldoGlobal -= selisih;
        if(katBaru=='M') budgetMakan -= selisih;
        if(katBaru=='J') budgetJajan -= selisih;

        cout << "Data berhasil diperbarui!\n";
        cout << "Sisa saldo sekarang : " << saldoGlobal << "\n";

        cout << "\nIngin mengubah data yang lain?\n";
        cout << "1. Ya\n2. Tidak\nMasukkan pilihan: ";
        cin >> pil;
        clearBuffer();

        if(pil == 1) continue;
        else if(pil == 2) return;
        else {
            cout << "Pilihan tidak tersedia!\n";
            return;
        }
    }
}
