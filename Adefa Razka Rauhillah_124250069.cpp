#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;


struct Lagu {
    char judul[100];
    char penyanyi[100];
    double durasi;
    int tahun;
};


int panjangStr(const char* s) {
    int i = 0;
    while (s[i] != '\0') i++;
    return i;
}

void salinStr(char* tujuan, const char* sumber) {
    int i = 0;
    while (sumber[i] != '\0') {
        tujuan[i] = sumber[i];
        i++;
    }
    tujuan[i] = '\0';
}


char toUpperChar(char c) {
    if (c >= 'a' && c <= 'z') return c - 32;
    return c;
}


int bandingStr(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        char ca = toUpperChar(a[i]);
        char cb = toUpperChar(b[i]);
        if (ca != cb) return ca - cb;
        i++;
    }
    return toUpperChar(a[i]) - toUpperChar(b[i]);
}

bool strKosong(const char* s) {
    return s[0] == '\0';
}

// Baca satu baris input (pengganti getline untuk char array)
void bacaBaris(char* buffer, int maks) {
    cin.getline(buffer, maks);
}


struct NodeBST {
    Lagu data;
    NodeBST* kiri;
    NodeBST* kanan;
    NodeBST(Lagu l) : data(l), kiri(NULL), kanan(NULL) {}
};


struct NodeQueue {
    Lagu data;
    NodeQueue* next;
    NodeQueue(Lagu l) : data(l), next(NULL) {}
};

struct Queue {
    NodeQueue* depan;
    NodeQueue* belakang;
    int ukuran;

    Queue() : depan(NULL), belakang(NULL), ukuran(0) {}

    bool kosong() { return depan == NULL; }

    void enqueue(Lagu l) {
        NodeQueue* NB = new NodeQueue(l);
        NB->next = NULL;
        if (kosong()) {
            depan = NB;
        } else {
            belakang->next = NB;
        }
        belakang = NB;
        ukuran++;
    }

    Lagu dequeue() {
        if (kosong()) {
            Lagu kosongL;
            kosongL.judul[0] = '\0';
            return kosongL;
        }
        NodeQueue* hapus = depan;
        Lagu info = hapus->data;
        depan = depan->next;
        if (depan == NULL) belakang = NULL;
        delete hapus;
        ukuran--;
        return info;
    }

    Lagu peek() {
        return depan->data;
    }
};


struct NodeStack {
    Lagu data;
    NodeStack* next;
    NodeStack(Lagu l) : data(l), next(NULL) {}
};

struct Stack {
    NodeStack* atas;
    int ukuran;

    Stack() : atas(NULL), ukuran(0) {}

    bool kosong() { return atas == NULL; }

    void push(Lagu l) {
        NodeStack* NB = new NodeStack(l);
        NB->next = atas;
        atas = NB;
        ukuran++;
    }

    Lagu pop() {
        if (kosong()) {
            Lagu kosongL;
            kosongL.judul[0] = '\0';
            return kosongL;
        }
        NodeStack* hapus = atas;
        Lagu info = hapus->data;
        atas = atas->next;
        delete hapus;
        ukuran--;
        return info;
    }
};

// ===== GLOBAL POINTER =====
NodeBST* root = NULL;
Queue playlistAktif;
Stack riwayat;


void printGaris() {
    for (int i = 0; i < 70; i++) cout << '-';
    cout << endl;
}

void printHeader(const char* judul) {
    cout << "\n";
    for (int i = 0; i < 35; i++) cout << '=';
    cout << "\n  " << judul << "\n";
    for (int i = 0; i < 35; i++) cout << '=';
    cout << "\n";
}

void printHeaderTabel() {
    cout << left
         << setw(28) << "Judul"
         << "| " << setw(14) << "Penyanyi"
         << "| " << setw(8) << "Durasi"
         << "| " << "Tahun Terbit" << endl;
    printGaris();
}

void printLaguTabel(const Lagu& l) {
    cout << left
         << setw(28) << l.judul
         << "| " << setw(14) << l.penyanyi
         << "| " << setw(8) << l.durasi
         << "| " << l.tahun << endl;
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pressAnyKey() {
    cout << "\nPress any key to continue . . . ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}


NodeBST* sisipBST(NodeBST* node, Lagu l) {
    if (node == NULL) return new NodeBST(l);

    int cmp = bandingStr(l.judul, node->data.judul);

    if (cmp < 0)
        node->kiri = sisipBST(node->kiri, l);
    else if (cmp > 0)
        node->kanan = sisipBST(node->kanan, l);
    else
        cout << "  [!] Lagu \"" << l.judul << "\" sudah ada di database!\n";

    return node;
}

NodeBST* cariMinBST(NodeBST* node) {
    NodeBST* bantu = node;
    while (bantu->kiri != NULL)
        bantu = bantu->kiri;
    return bantu;
}

NodeBST* hapusBST(NodeBST* node, const char* judul) {
    if (node == NULL) return NULL;

    int cmp = bandingStr(judul, node->data.judul);

    if (cmp < 0)
        node->kiri = hapusBST(node->kiri, judul);
    else if (cmp > 0)
        node->kanan = hapusBST(node->kanan, judul);
    else {
        if (node->kiri == NULL) {
            NodeBST* hapus = node->kanan;
            delete node;
            return hapus;
        } else if (node->kanan == NULL) {
            NodeBST* hapus = node->kiri;
            delete node;
            return hapus;
        }
        NodeBST* penggantiNode = cariMinBST(node->kanan);
        node->data = penggantiNode->data;
        node->kanan = hapusBST(node->kanan, penggantiNode->data.judul);
    }
    return node;
}

NodeBST* cariBST(NodeBST* node, const char* judul) {
    if (node == NULL) return NULL;

    int cmp = bandingStr(judul, node->data.judul);

    if (cmp == 0) return node;
    if (cmp < 0)  return cariBST(node->kiri, judul);
    return cariBST(node->kanan, judul);
}

void preorder(NodeBST* node) {
    if (node == NULL) return;
    printLaguTabel(node->data);
    preorder(node->kiri);
    preorder(node->kanan);
}

void inorder(NodeBST* node) {
    if (node == NULL) return;
    inorder(node->kiri);
    printLaguTabel(node->data);
    inorder(node->kanan);
}

void postorder(NodeBST* node) {
    if (node == NULL) return;
    postorder(node->kiri);
    postorder(node->kanan);
    printLaguTabel(node->data);
}

bool bstKosong() { return root == NULL; }

void tambahLagu() {
    printHeader("TAMBAH LAGU");
    Lagu l;

    cout << "  Judul Lagu    : ";
    cin.ignore();
    bacaBaris(l.judul, 100);
    if (strKosong(l.judul)) {
        cout << "  [!] Judul lagu tidak boleh kosong!\n";
        pressAnyKey();
        return;
    }

    cout << "  Penyanyi      : ";
    bacaBaris(l.penyanyi, 100);

    cout << "  Tahun Terbit  : ";
    while (!(cin >> l.tahun) || l.tahun < 1900 || l.tahun > 2100) {
        cout << "  [!] Tahun tidak valid. Masukkan ulang: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "  Durasi Lagu   : ";
    while (!(cin >> l.durasi) || l.durasi <= 0) {
        cout << "  [!] Durasi tidak valid. Masukkan ulang: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    root = sisipBST(root, l);
    cout << "\n  Lagu berhasil ditambahkan!\n";
    pressAnyKey();
}


void tampilkanPlaylist() {
    printHeader("TAMPILKAN PLAYLIST");
    if (bstKosong()) {
        cout << "  [!] Database lagu kosong!\n";
        pressAnyKey();
        return;
    }

    cout << "\n  Pilih metode penampilan:\n";
    cout << "  1. Preorder\n";
    cout << "  2. Inorder\n";
    cout << "  3. Postorder\n";
    cout << "  Pilih: ";
    int pilih;
    if (!(cin >> pilih) || pilih < 1 || pilih > 3) {
        cout << "  [!] Pilihan tidak valid!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        pressAnyKey();
        return;
    }

    cout << "\n";
    printHeaderTabel();
    switch (pilih) {
        case 1: preorder(root);  break;
        case 2: inorder(root);   break;
        case 3: postorder(root); break;
    }
    pressAnyKey();
}


void cariLagu() {
    printHeader("CARI LAGU");
    if (bstKosong()) {
        cout << "  [!] Database lagu kosong!\n";
        pressAnyKey();
        return;
    }

    char judul[100];
    cout << "  Masukkan judul lagu: ";
    cin.ignore();
    bacaBaris(judul, 100);

    NodeBST* hasil = cariBST(root, judul);

    if (hasil == NULL) {
        cout << "  [!] Lagu \"" << judul << "\" tidak ditemukan!\n";
    } else {
        cout << "\n  === DATA LAGU ===\n";
        cout << "  Judul    : " << hasil->data.judul    << "\n";
        cout << "  Penyanyi : " << hasil->data.penyanyi << "\n";
        cout << "  Tahun    : " << hasil->data.tahun    << "\n";
        cout << "  Durasi   : " << hasil->data.durasi   << " menit\n";
    }
    pressAnyKey();
}


void tambahKePlaylist() {
    printHeader("TAMBAH LAGU KE PLAYLIST");
    if (bstKosong()) {
        cout << "  [!] Database lagu kosong! Tambahkan lagu terlebih dahulu.\n";
        pressAnyKey();
        return;
    }

    char judul[100];
    cout << "  Masukkan judul lagu: ";
    cin.ignore();
    bacaBaris(judul, 100);

    NodeBST* hasil = cariBST(root, judul);

    if (hasil == NULL) {
        cout << "  [!] Lagu \"" << judul << "\" tidak ditemukan di database!\n";
    } else {
        playlistAktif.enqueue(hasil->data);
        cout << "  Lagu berhasil ditambahkan ke playlist!\n";
    }
    pressAnyKey();
}


void tampilkanPlaylistAktif() {
    printHeader("PLAYLIST AKTIF");
    if (playlistAktif.kosong()) {
        cout << "  [!] Playlist aktif kosong!\n";
        pressAnyKey();
        return;
    }

    printHeaderTabel();
    NodeQueue* bantu = playlistAktif.depan;
    while (bantu != NULL) {
        printLaguTabel(bantu->data);
        bantu = bantu->next;
    }
    pressAnyKey();
}


void putarLagu() {
    printHeader("PUTAR LAGU");
    if (playlistAktif.kosong()) {
        cout << "  [!] Playlist aktif kosong! Tambahkan lagu ke playlist terlebih dahulu.\n";
        pressAnyKey();
        return;
    }

    while (!playlistAktif.kosong()) {
        Lagu l = playlistAktif.dequeue();
        riwayat.push(l);

        cout << "\n  ";
        for (int i = 0; i < 35; i++) cout << '=';
        cout << "\n  Sedang memutar:\n";
        cout << "  " << l.judul << " - " << l.penyanyi << "\n  ";
        for (int i = 0; i < 35; i++) cout << '=';
        cout << "\n";

        if (!playlistAktif.kosong()) {
            cout << "\n  1. Lagu Berikutnya\n";
            cout << "  2. Stop Playlist\n";
            cout << "  Pilih: ";
            int p;
            if (!(cin >> p) || p == 2) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }
    }
    pressAnyKey();
}


void replayLagu() {
    printHeader("REPLAY LAGU");
    if (bstKosong()) {
        cout << "  [!] Database lagu kosong!\n";
        pressAnyKey();
        return;
    }

    char judul[100];
    cout << "  Masukkan judul lagu: ";
    cin.ignore();
    bacaBaris(judul, 100);

    NodeBST* hasil = cariBST(root, judul);
    if (hasil == NULL) {
        cout << "  [!] Lagu \"" << judul << "\" tidak ditemukan!\n";
        pressAnyKey();
        return;
    }

    Lagu l = hasil->data;
    cout << "\n  === MODE REPLAY ===\n";
    cout << "  1. Replay berdasarkan jumlah\n";
    cout << "  2. Replay berdasarkan menit\n";
    cout << "  Pilih: ";
    int mode;
    if (!(cin >> mode) || (mode != 1 && mode != 2)) {
        cout << "  [!] Pilihan tidak valid!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        pressAnyKey();
        return;
    }

    if (mode == 1) {
        int jumlah;
        cout << "  Berapa kali replay: ";
        while (!(cin >> jumlah) || jumlah <= 0) {
            cout << "  [!] Jumlah tidak valid. Masukkan ulang: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "\n  Memutar lagu...\n";
        for (int i = 1; i <= jumlah; i++) {
            cout << "  " << i << ". " << l.judul << " - " << l.penyanyi << "\n";
            riwayat.push(l);
        }
    } else {
        double menit;
        cout << "  Putar selama berapa menit: ";
        while (!(cin >> menit) || menit <= 0) {
            cout << "  [!] Menit tidak valid. Masukkan ulang: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        int jumlah = (int)(menit / l.durasi);
        if (jumlah == 0) jumlah = 1;
        cout << "\n  Lagu diputar sebanyak " << jumlah << " kali\n";
        for (int i = 1; i <= jumlah; i++) {
            cout << "  " << i << ". " << l.judul << " - " << l.penyanyi << "\n";
            riwayat.push(l);
        }
    }
    pressAnyKey();
}


void riwayatLagu() {
    printHeader("RIWAYAT LAGU");
    if (riwayat.kosong()) {
        cout << "  [!] Belum ada riwayat pemutaran!\n";
        pressAnyKey();
        return;
    }

    printHeaderTabel();
    NodeStack* bantu = riwayat.atas;
    while (bantu != NULL) {
        printLaguTabel(bantu->data);
        bantu = bantu->next;
    }
    pressAnyKey();
}

void hapusLagu() {
    printHeader("HAPUS LAGU");
    if (bstKosong()) {
        cout << "  [!] Database lagu kosong!\n";
        pressAnyKey();
        return;
    }

    char judul[100];
    cout << "  Masukkan judul lagu yang ingin dihapus: ";
    cin.ignore();
    bacaBaris(judul, 100);

    NodeBST* hasil = cariBST(root, judul);
    if (hasil == NULL) {
        cout << "  [!] Lagu \"" << judul << "\" tidak ditemukan!\n";
    } else {
        root = hapusBST(root, judul);
        cout << "  Lagu berhasil dihapus!\n\n";
        if (!bstKosong()) {
            printHeaderTabel();
            inorder(root);
        } else {
            cout << "  [i] Database lagu sekarang kosong.\n";
        }
    }
    pressAnyKey();
}


int main() {
    int pilihan;
    do {
        clearScreen();
        cout << "\n";
        cout << "  ===== 2PLAY =====\n";
        cout << "  1. Tambah Lagu\n";
        cout << "  2. Tampilkan Lagu\n";
        cout << "  3. Cari Lagu\n";
        cout << "  4. Replay Lagu\n";
        cout << "  5. Riwayat Lagu\n";
        cout << "  6. Hapus Lagu\n";
        cout << "  7. Keluar\n";
        cout << "  Pilih Menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [!] Input tidak valid!\n";
            pressAnyKey();
            continue;
        }

        switch (pilihan) {
            case 1:  tambahLagu();        break;
            case 2:  tampilkanPlaylist(); break;
            case 3:  cariLagu();          break;
            case 4:  replayLagu();        break;
            case 5:  riwayatLagu();       break;
            case 6:  hapusLagu();         break;
            case 7:  cout << "\n  Terima kasih telah menggunakan program.\n\n"; break;
            default: cout << "  [!] Pilihan tidak valid!\n"; pressAnyKey(); break;
        }
    } while (pilihan != 7);

    return 0;
}
