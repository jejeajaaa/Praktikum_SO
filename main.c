/* main.c
   Program: fork + wait + looping 10x
   Menampilkan output "Child" dan "Parent" secara terpisah (sinkron)
   Penjelasan diberikan langsung sebagai komentar baris (line-by-line)
*/

#include <unistd.h>     // fork(), sleep(), getpid()
#include <stdio.h>      // printf(), fflush()
#include <stdlib.h>     // exit()
#include <sys/wait.h>   // wait()
#include <sys/types.h>  // pid_t

int main(void)
{
    // Deklarasi variabel
    int pid;            // Menyimpan Process ID hasil fork()
    int i;              // Variabel counter untuk loop
    int endvalue;       // Batas jumlah perulangan

    // Inisialisasi batas loop sebanyak 10 kali saja (sesuai permintaan)
    endvalue = 10;

    // Cetak pesan sebelum proses membelah diri (hanya muncul 1 kali)
    printf("calling fork()\n");

    // MEMBUAT PROSES BARU (FORK)
    // Di baris ini, sistem menyalin proses:
    // - Proses Parent akan menerima nilai pid > 0 (ID anaknya)
    // - Proses Child akan menerima nilai pid == 0
    pid = fork();

    // CEK ERROR: Apakah fork berhasil?
    if (pid < 0)
    {
        // Jika pid negatif, berarti memori penuh atau error sistem
        printf("Fork failed\n");
        // Keluar program karena gagal total
        exit(0);
    }
    // CEK CHILD: Jika pid == 0, ini adalah wilayah Anak
    else if (pid == 0)
    {
        // --- INI BAGIAN CHILD ---

        // Child melakukan loop dari 0 sampai 9 (total 10 kali)
        for (i = 0; i < endvalue; i++)
        {
            // Mencetak kata "Child"
            printf("Child\n");
            
            // fflush memastikan teks langsung muncul di layar (tidak tertahan di buffer)
            fflush(stdout);
        }

        // Setelah loop 10x selesai, bagian Child selesai di sini.
    }
    // CEK PARENT: Jika pid > 0, ini adalah wilayah Induk
    else
    {
        // --- INI BAGIAN PARENT ---

        // SANGAT PENTING: Parent disuruh menunggu (wait)
        // Parent diam di sini sampai Child selesai looping 10x tadi.
        wait(NULL);

        // Setelah Child selesai, baru Parent mulai loop-nya sendiri
        // Loop dari 0 sampai 9 (total 10 kali)
        for(i = 0; i < endvalue; i++)
        {
            // Mencetak kata "Parent"
            printf("Parent\n");
            
            // Pastikan teks segera muncul
            fflush(stdout);
        }

        // Tanda bahwa seluruh proses (anak dan induk) sudah beres
        printf("Child Complete\n");

        // Parent selesai -> keluar program dengan sukses
        exit(0);
    }
    
    return 0;
}


