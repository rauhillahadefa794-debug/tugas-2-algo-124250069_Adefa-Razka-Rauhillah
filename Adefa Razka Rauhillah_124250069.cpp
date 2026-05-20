#include <iostream>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// ===== STRUKTUR DATA LAGU (Record) =====
struct Lagu {
    string judul;
    string penyanyi;
    double durasi;
    int tahun;
};

// ===== BST (Pohon Telusur Biner) =====
struct NodeBST {
    Lagu data;
    NodeBST* kiri;
    NodeBST* kanan;
    NodeBST(Lagu l) : data(l), kiri(NULL), kanan(NULL) {} // Menggunakan NULL sesuai modul
};

// ===== QUEUE (Antrian untuk playlist pemutaran - Prinsip FIFO) =====
struct NodeQueue {
    Lagu data;
    NodeQueue* next;
    NodeQueue(Lagu l) : data(l), next(NULL) {}
};

struct Queue {
    NodeQueue* depan;
    NodeQueue* belakang;
    int ukuran;
    
    // Inisialisasi awal Queue (buatqueue)
    Queue() : depan(NULL), belakang(NULL), ukuran(0) {}

    // Mengecek Queue Kosong
    bool kosong() { return depan == NULL; }

    // Operasi Menambah Elemen Baru (Enqueue) di posisi belakang
    void enqueue(Lagu l) {
        NodeQueue* NB = new NodeQueue(l); // NB = Node Baru
        NB->next = NULL;
        
        if (kosong()) {
            depan = NB; // Jika kosong, depan dan belakang menunjuk ke NB
        } else {
            belakang->next = NB; // Sambungkan node belakang saat ini ke NB
        }
        belakang = NB; // Update posisi belakang
        ukuran++;
    }

    // Operasi Mengambil Elemen Paling Depan (Dequeue)
    Lagu dequeue() {
        if (kosong()) throw runtime_error("Queue kosong!");
        
        NodeQueue* hapus = depan; // Pointer untuk node yang akan dihapus
        Lagu info = hapus->data;  // Simpan info data (Info Dequeue)
        
        depan = depan->next;      // Geser depan ke node berikutnya
        if (depan == NULL) {
            belakang = NULL;
        }
        
        delete hapus; // Bebaskan memori
        ukuran--;
        return info;
    }

    Lagu peek() {
        if (kosong()) throw runtime_error("Queue kosong!");
        return depan->data;
    }
};

// ===== STACK (Tumpukan untuk riwayat pemutaran - Prinsip LIFO) =====
struct NodeStack {
    Lagu data;
    NodeStack* next;
    NodeStack(Lagu l) : data(l), next(NULL) {}
};

struct Stack {
    NodeStack* atas; // top
    int ukuran;
    
    // Inisialisasi awal Stack (buatstack)
    Stack() : atas(NULL), ukuran(0) {}

    // Mengecek Stack Kosong
    bool kosong() { return atas == NULL; }

    // Operasi Menambah Elemen Baru (Push) di posisi paling atas (top)
    void push(Lagu l) {
        NodeStack* NB = new NodeStack(l); // NB = Node Baru
        NB->next = NULL;
        
        if (kosong()) {
            atas = NB;
        } else {
            NB->next = atas; // Sambungkan node baru ke atas saat ini
            atas = NB;       // Pindahkan atas ke node baru
        }
        ukuran++;
    }

    // Operasi Mengambil Elemen Teratas (Pop)
    Lagu pop() {
        if (kosong()) throw runtime_error("Stack kosong!");
        
        NodeStack* hapus = atas; // Pointer untuk node yang akan dihapus
        Lagu info = hapus->data; // Simpan info data (Info Pop)
        
        atas = atas->next;       // Turunkan posisi atas
        delete hapus;            // Bebaskan memori
        ukuran--;
        return info;
    }

    Lagu peek() {
        if (kosong()) throw runtime_error("Stack kosong!");
        return atas->data;
    }
};

// ===== GLOBAL POINTER =====
NodeBST* root = NULL;
Queue playlistAktif;
Stack riwayat;

// ===== FUNGSI UTILITAS =====
void printGaris() {
    cout << string(70, '-') << endl;
}

void printHeader(string judul) {
    cout << "\n" << string(35, '=') << endl;
    cout << "  " << judul << endl;
    cout << string(35, '=') << endl;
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

string toUpper(string s) {
    transform(s.begin(), s.end(), s.begin(), ::toupper);
    return s;
}

// ===== OPERASI BST =====
NodeBST* sisipBST(NodeBST* node, Lagu l) {
    if (node == NULL) return new NodeBST(l);
    
    string judulBaru = toUpper(l.judul);
    string judulNode = toUpper(node->data.judul);
    
    if (judulBaru < judulNode)
        node->kiri = sisipBST(node->kiri, l);
    else if (judulBaru > judulNode)
        node->kanan = sisipBST(node->kanan, l);
    else
        cout << "  [!] Lagu \"" << l.judul << "\" sudah ada di database!\n";
        
    return node;
}

NodeBST* cariMinBST(NodeBST* node) {
    NodeBST* bantu = node; // Menggunakan iterator bantu
    while (bantu->kiri != NULL) {
        bantu = bantu->kiri;
    }
    return bantu;
}

NodeBST* hapusBST(NodeBST* node, string judul) {
    if (node == NULL) return NULL;
    
    string judulCari = toUpper(judul);
    string judulNode = toUpper(node->data.judul);
    
    if (judulCari < judulNode)
        node->kiri = hapusBST(node->kiri, judul);
    else if (judulCari > judulNode)
        node->kanan = hapusBST(node->kanan, judul);
    else {
        // Node dengan satu anak atau tanpa anak
        if (node->kiri == NULL) {
            NodeBST* hapus = node->kanan;
            delete node;
            return hapus;
        } else if (node->kanan == NULL) {
            NodeBST* hapus = node->kiri;
            delete node;
            return hapus;
        }
        // Node dengan dua anak
        NodeBST* penggantiNode = cariMinBST(node->kanan);
        node->data = penggantiNode->data;
        node->kanan = hapusBST(node->kanan, penggantiNode->data.judul);
    }
    return node;
}

// Pencarian pada BST
NodeBST* cariBST(NodeBST* node, string judul) {
    if (node == NULL) return NULL;
    
    string judulCari = toUpper(judul);
    string judulNode = toUpper(node->data.judul);
    
    if (judulCari == judulNode) return node;
    if (judulCari < judulNode) return cariBST(node->kiri, judul);
    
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

// ===== MENU 1: TAMBAH LAGU =====
void tambahLagu() {
    printHeader("TAMBAH LAGU");
    Lagu l;
    cout << "  Judul Lagu    : "; cin.ignore(); getline(cin, l.judul);
    if (l.judul.empty()) {
        cout << "  [!] Judul lagu tidak boleh kosong!\n";
        pressAnyKey();
        return;
    }
    cout << "  Penyanyi      : "; getline(cin, l.penyanyi);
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

// ===== MENU 2: TAMPILKAN PLAYLIST BST =====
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
        case 1: preorder(root); break;
        case 2: inorder(root); break;
        case 3: postorder(root); break;
    }
    pressAnyKey();
}

// ===== MENU 3: CARI LAGU =====
void cariLagu() {
    printHeader("CARI LAGU");
    if (bstKosong()) {
        cout << "  [!] Database lagu kosong!\n";
        pressAnyKey();
        return;
    }
    string judul;
    cout << "  Masukkan judul lagu: "; cin.ignore(); getline(cin, judul);
    
    NodeBST* hasil = cariBST(root, judul);
    
    if (hasil == NULL) {
        cout << "  [!] Lagu \"" << judul << "\" tidak ditemukan!\n";
    } else {
        cout << "\n  === DATA LAGU ===\n";
        cout << "  Judul    : " << hasil->data.judul << "\n";
        cout << "  Penyanyi : " << hasil->data.penyanyi << "\n";
        cout << "  Tahun    : " << hasil->data.tahun << "\n";
        cout << "  Durasi   : " << hasil->data.durasi << " menit\n";
    }
    pressAnyKey();
}

// ===== MENU 4: TAMBAH LAGU KE PLAYLIST AKTIF =====
void tambahKePlaylist() {
    printHeader("TAMBAH LAGU KE PLAYLIST");
    if (bstKosong()) {
        cout << "  [!] Database lagu kosong! Tambahkan lagu terlebih dahulu.\n";
        pressAnyKey();
        return;
    }
    string judul;
    cout << "  Masukkan judul lagu: "; cin.ignore(); getline(cin, judul);
    
    NodeBST* hasil = cariBST(root, judul);
    
    if (hasil == NULL) {
        cout << "  [!] Lagu \"" << judul << "\" tidak ditemukan di database!\n";
    } else {
        playlistAktif.enqueue(hasil->data);
        cout << "  Lagu berhasil ditambahkan ke playlist!\n";
    }
    pressAnyKey();
}

// ===== MENU 5: TAMPILKAN PLAYLIST AKTIF =====
void tampilkanPlaylistAktif() {
    printHeader("PLAYLIST AKTIF");
    if (playlistAktif.kosong()) {
        cout << "  [!] Playlist aktif kosong!\n";
        pressAnyKey();
        return;
    }
    printHeaderTabel();
    
    // Iterator penelusuran (traversal) seperti pada materi Linked List
    NodeQueue* bantu = playlistAktif.depan; 
    while (bantu != NULL) {
        printLaguTabel(bantu->data);
        bantu = bantu->next;
    }
    pressAnyKey();
}

// ===== MENU 6: PUTAR LAGU =====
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
        
        cout << "\n  " << string(35, '=') << "\n";
        cout << "  Sedang memutar:\n";
        cout << "  " << l.judul << " - " << l.penyanyi << "\n";
        cout << "  " << string(35, '=') << "\n";
        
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

// ===== MENU 7: REPLAY LAGU =====
void replayLagu() {
    printHeader("REPLAY LAGU");
    if (bstKosong()) {
        cout << "  [!] Database lagu kosong!\n";
        pressAnyKey();
        return;
    }
    string judul;
    cout << "  Masukkan judul lagu: "; cin.ignore(); getline(cin, judul);
    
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

// ===== MENU 8: RIWAYAT LAGU =====
void riwayatLagu() {
    printHeader("RIWAYAT LAGU");
    if (riwayat.kosong()) {
        cout << "  [!] Belum ada riwayat pemutaran!\n";
        pressAnyKey();
        return;
    }
    printHeaderTabel();
    
    // Iterator penelusuran (traversal) menggunakan variabel bantu
    NodeStack* bantu = riwayat.atas; 
    while (bantu != NULL) {
        printLaguTabel(bantu->data);
        bantu = bantu->next; // Pindah ke node bawahnya
    }
    pressAnyKey();
}

// ===== MENU 9: HAPUS LAGU =====
void hapusLagu() {
    printHeader("HAPUS LAGU");
    if (bstKosong()) {
        cout << "  [!] Database lagu kosong!\n";
        pressAnyKey();
        return;
    }
    string judul;
    cout << "  Masukkan judul lagu yang ingin dihapus: "; cin.ignore(); getline(cin, judul);
    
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

// ===== MAIN =====
int main() {
    int pilihan;
    do {
        clearScreen();
        cout << "\n";
        cout << "  ===== 2PLAY =====\n";
        cout << "  1. Tambah Lagu\n";
        cout << "  2. Tampilkan Playlist (BST)\n";
        cout << "  3. Cari Lagu\n";
        cout << "  4. Tambah Lagu ke Playlist Aktif\n";
        cout << "  5. Tampilkan Playlist Aktif\n";
        cout << "  6. Putar Lagu\n";
        cout << "  7. Replay Lagu\n";
        cout << "  8. Riwayat Lagu\n";
        cout << "  9. Hapus Lagu\n";
        cout << "  10. Keluar\n";
        cout << "  Pilih Menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [!] Input tidak valid!\n";
            pressAnyKey();
            continue;
        }

        switch (pilihan) {
            case 1:  tambahLagu(); break;
            case 2:  tampilkanPlaylist(); break;
            case 3:  cariLagu(); break;
            case 4:  tambahKePlaylist(); break;
            case 5:  tampilkanPlaylistAktif(); break;
            case 6:  putarLagu(); break;
            case 7:  replayLagu(); break;
            case 8:  riwayatLagu(); break;
            case 9:  hapusLagu(); break;
            case 10: cout << "\n  Terima kasih telah menggunakan program.\n\n"; break;
            default: cout << "  [!] Pilihan tidak valid!\n"; pressAnyKey(); break;
        }
    } while (pilihan != 10);

    return 0;
}
