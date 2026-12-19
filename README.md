# AVL Tree (C)

Implementasi struktur data **AVL Tree** (*self-balancing Binary Search Tree*) berbasis bahasa C dengan antarmuka CLI interaktif. Program ini menangani penyisipan, pencarian, penghapusan, dan penampilan data secara terurut (*in-order*) sekaligus menjaga keseimbangan tinggi pohon secara otomatis melalui rotasi **LL, RR, LR, dan RL**.

Program hanya menggunakan *standard library* C (`stdio.h` dan `stdlib.h`), sehingga bisa langsung di-*compile* tanpa dependensi tambahan.

## Fitur Utama

* **Insert:** Menambahkan nilai bertipe integer ke dalam AVL Tree dan langsung menyeimbangkan ulang (*rebalance*) cabang yang terdampak. Nilai duplikat otomatis diabaikan.
* **Search:** Mencari nilai secara iteratif dan mengembalikan **tinggi (`height`)** node tersebut (node daun / *leaf* memiliki `height = 1`, sedangkan `NULL` bernilai `0`).
* **Delete:** Menghapus nilai dari pohon menggunakan *in-order successor* untuk node dengan dua anak, lalu memanggil fungsi penyeimbangan kembali.
* **Show (Infix / In-order):** Menampilkan seluruh isi pohon secara terurut dari nilai terkecil ke terbesar beserta tinggi masing-masing node.
* **Quit:** Membebaskan seluruh alokasi memori node secara *post-order* sebelum keluar dari program.

## Cara Kerja Penyeimbangan

Setiap kali `balance()` dijalankan, program menghitung *Balance Factor* (`BF = height(left) - height(right)`):

* **BF > 1 (berat ke kiri):** melakukan rotasi **`lr`** jika anak kiri lebih berat ke kanan (`r > l`), atau **`ll`** jika sebaliknya.
* **BF < -1 (berat ke kanan):** melakukan rotasi **`rr`** jika anak kanan sama atau lebih berat ke kanan (`r >= l`), atau **`rl`** jika lebih berat ke kiri.
* **-1 ≤ BF ≤ 1:** memperbarui tinggi node menjadi `1 + max(L, R)`.

Keempat fungsi rotasi (`ll`, `rr`, `lr`, `rl`) memperbarui isi dan tautan node langsung *in-place* (menukar nilai serta alokasi/dealokasi node bantu), sehingga pointer global `root` tidak perlu berubah alamat.

## Cara Compile dan Menjalankan

Pastikan compiler C (seperti `gcc` / MinGW) sudah terinstal.

1. **Clone repositori dan masuk ke folder proyek:**
   ```bash
   git clone [https://github.com/baguswisnu452-glitch/AVL-TREE.git](https://github.com/baguswisnu452-glitch/AVL-TREE.git)
   cd AVL-TREE
   ```

2. **Compile `avl_tree.c`:**
   ```bash
   gcc avl_tree.c -o avl_tree
   ```

3. **Jalankan program:**
   * **Windows (PowerShell / CMD):**
     ```powershell
     .\avl_tree.exe
     ```
   * **Linux / macOS:**
     ```bash
     ./avl_tree
     ```

## Panduan Penggunaan

Saat program berjalan, menu berikut akan muncul:

```text
-- AVL Tree --
[1] Insert
[2] Search
[3] Delete
[4] Show
[5] Quit
Enter your choice (1-5):
```

* **`[1]` Insert:** Masukkan bilangan bulat yang ingin ditambahkan. Jika nilai sudah ada di pohon, tidak ada node baru yang dibuat.
* **`[2]` Search:** Masukkan nilai yang dicari.
  * Jika ditemukan: `Value <angka> found at height <tinggi>`
  * Jika tidak ada: `The value <angka> not found!`
* **`[3]` Delete:** Masukkan nilai yang ingin dihapus. Jika nilai tidak ditemukan, program menampilkan `The value <angka> not found!`.
* **`[4]` Show:** Menampilkan seluruh node secara *in-order* dengan format:
  ```text
  Infix: (val: 10, height: 1) (val: 20, height: 2) (val: 30, height: 1)
  ```
* **`[5]` Quit:** Membersihkan memori seluruh node dan menghentikan program.

## Catatan Teknis

* **Tipe data & duplikasi:** Program hanya menerima input bilangan bulat (`int`) tanpa spasi atau karakter non-angka, dan tidak menyimpan nilai kembar.
* **Konvensi tinggi (`height`):** Nilai yang ditampilkan pada `Search` dan `Show` adalah tinggi node yang dihitung dari bawah (`leaf = 1`), bukan kedalaman (*depth*) dari `root`.
*