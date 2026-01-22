#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

using namespace std;

// ================= STRUCT NODE =================
// terdiri dari data lagu dan dua pointer (next & prev) untuk navigasi
struct Lagu {
    string judul;
    string penyanyi;
    int durasi;
    Lagu* next;
    Lagu* prev;
};

// ================= CLASS MEDIA PLAYER =================
class MediaPlayer {
private:
    Lagu* head;
    Lagu* current;
    int totalLagu;

public:
    MediaPlayer() {
        head = NULL;
        current = NULL;
        totalLagu = 0;
    }

    // Tambah lagu ke Double Linked Circular List
    void tambahLagu(string judul, string penyanyi, int durasi) {
        Lagu* baru = new Lagu;
        baru->judul = judul;
        baru->penyanyi = penyanyi;
        baru->durasi = durasi;

        // node pertama menunjuk dirinya sendiri hingga membentuk circular list
        if (head == NULL) {
            head = baru;
            head->next = head;
            head->prev = head;

        // node baru dihubungkan ke node terakhir dan node pertama sehingga list tetap berputar dan dua arah
        } else {
            Lagu* tail = head->prev;
            tail->next = baru;
            baru->prev = tail;
            baru->next = head;
            head->prev = baru;
        }
        totalLagu++;
    }

    // menampilkan informasi lagu
    void tampilkanLagu() {
        int posisi = 1;
        Lagu* temp = head;
        while (temp != current) {
            temp = temp->next;
            posisi++;
        }

        cout << "\n===== MEDIA PLAYER =====\n";
        cout << "Judul    : " << current->judul << endl;
        cout << "Penyanyi : " << current->penyanyi << endl;
        cout << "Durasi   : " << current->durasi << " detik\n";
        cout << "Posisi   : Lagu " << posisi << " dari " << totalLagu << endl;
        cout << "========================\n";
    }

    // mainkan satu lagu
    void putarLagu() {
        tampilkanLagu();
        for (int i = 1; i <= current->durasi; i++) {
            cout << "Memutar... " << i << " detik\r";
            cout.flush();
#ifdef _WIN32
            Sleep(1000);
#else
            sleep(1);
#endif
        }
        cout << endl;
    }

    // pergantian lagu dilakukan dengan next & prev tanpa pengecekan batas, karena list bersifat circular
    void nextLagu() { current = current->next; }
    void prevLagu() { current = current->prev; }

    // Jalankan Media Player (ENTER otomatis)
    void jalankan() {
        if (head == NULL) {
            cout << "Playlist kosong.\n";
            return;
        }

        current = head;

        while (true) {
            putarLagu();

            cout << "\nMenu:\n";
            cout << "n : Next\n";
            cout << "p : Previous\n";
            cout << "q : Quit\n";
            cout << "ENTER : Lanjut otomatis\n";
            cout << "Pilihan: ";

            string input;
            getline(cin, input);

            if (input == "q" || input == "Q") {
                cout << "Media Player dihentikan.\n";
                break;
            }
            else if (input == "n" || input == "N") {
                nextLagu();
            }
            else if (input == "p" || input == "P") {
                prevLagu();
            }
            else {
                // ENTER ditekan → otomatis ke lagu berikutnya
                nextLagu();
            }
        }
    }
};

// ================= MAIN =================
int main() {
    MediaPlayer mp;

    mp.tambahLagu("Hitchin a ride", "Greenday", 5);
    mp.tambahLagu("Come out and play", "the offspring", 6);
    mp.tambahLagu("Knight of cydonia", "Muse", 4);
    mp.tambahLagu("Stand by me", "oasis", 5);
    mp.tambahLagu("What`s up", "4 non blondes", 4);

    mp.jalankan();
    return 0;
}
