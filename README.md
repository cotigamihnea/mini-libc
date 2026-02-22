# Implementare Mini-libc (Standard C Library Minimalistă)

## Funcționalități

1. **Gestiunea Memoriei (`<stdlib.h>`, `<sys/mman.h>`)**:
   - Oferă funcții esențiale pentru alocarea și eliberarea dinamică a memoriei direct în *userspace*.
   - Utilizează direct apeluri de sistem (`mmap`, `munmap`, `mremap`).
   - Menține o evidență clară a blocurilor de memorie alocate printr-o structură de tip listă dublu înlănțuită.

2. **Operații pe Șiruri de Caractere și Memorie (`<string.h>`)**:
   - Implementare *freestanding* ("de la zero") a setului complet de funcții clasice C pentru manipularea șirurilor (string-urilor) și a blocurilor de octeți (memorie).

3. **Sistem de Fișiere și Operații I/O (`<unistd.h>`, `<fcntl.h>`, `<sys/stat.h>`, `<stdio.h>`)**:
   - Asigură crearea, deschiderea, citirea, scrierea și închiderea fișierelor (wrappers peste file descriptori).
   - Obține metadatele fișierelor (dimensiune, permisiuni etc.).
   - Expune funcții de I/O standard, precum scrierea la consolă.

4. **Timp și Controlul Proceselor (`<time.h>`, `<stdlib.h>`)**:
   - Suspendă execuția procesului curent la nivel de secundă sau nanosecundă.
   - Permite terminarea sigură a procesului, transmițând un cod de ieșire către kernel.

---

### 1. **Gestiunea Memoriei**
- **`mmap` / `munmap` / `mremap`**: Sunt wrappere directe peste apelurile de sistem cu numerele 9, 11 și 25. Gestionează maparea și demaparea memoriei în spațiul procesului, setând automat variabila `errno` în caz de eșec.
- **Sistemul `mem_list`**: O listă dublu înlănțuită alocată "in-band" utilizată intern pentru a salva adresa de start și dimensiunea fiecărui bloc de memorie cerut de utilizator. Această structură este obligatorie pentru a ști câți octeți trebuie eliberați sau realocați.
- **`malloc` / `calloc`**: Solicită memorie anonimă de la sistem prin `mmap` și înregistrează blocul în lista internă. `calloc` are avantajul suplimentar de a zero-iza memoria folosind funcția proprie `memset`.
- **`free`**: Identifică blocul de memorie primit ca parametru căutându-l în `mem_list`, îl eliberează efectiv folosind `munmap` și șterge intrarea din listă de evidență.
- **`realloc` / `reallocarray`**: Gestionează redimensionarea blocurilor. Caută blocul vechi în `mem_list` și utilizează apelul de sistem `mremap` cu flag-ul `MREMAP_MAYMOVE`, permițând sistemului de operare să mute datele într-o altă zonă de memorie mai mare dacă este necesar.

### 2. **Operații pe Șiruri și Memorie (`string.c`)**
- **`strcpy` / `strncpy` / `strcat` / `strncat`**: Copiază sau adaugă (concatenează) caractere de la o sursă la o destinație. Versiunile cu `n` oferă o protecție suplimentară copiind doar un număr maxim de octeți (`size_t len`) pentru a preveni buffer overflow-urile.
- **`strcmp` / `strncmp`**: Compară lexicografic două șiruri de caractere octet cu octet, returnând `-1`, `1` sau `0` în momentul în care detectează prima diferență sau ating terminatorul `\0`.
- **`strlen`**: Calculează iterativ lungimea exactă a unui string, oprindu-se la întâlnirea caracterului NULL.
- **`strchr` / `strrchr`**: Caută prima (iterare de la stânga) sau ultima (iterare de la dreapta la stânga) apariție a unui caracter dat într-un șir, returnând un pointer către acea poziție.
- **`strstr` / `strrstr`**: Implementează logica de potrivire pentru a găsi prima sau ultima apariție a unui sub-șir (`needle`) într-un text mai mare (`haystack`).
- **`memcpy` / `memmove` / `memset` / `memcmp`**: Manipulează secțiuni brute de memorie (fără a ține cont de formatul de text), asigurând funcții de copiere exactă, inițializare cu o anumită valoare sau comparare directă a octeților.

### 3. **Sistem de Fișiere și I/O**
- **`open` / `close`**: Wrappere pentru deschiderea și închiderea file descriptorilor. `open` folosește macro-urile din `<stdarg.h>` (`va_start`, `va_arg`) pentru a gestiona numărul variabil de argumente necesar atunci când se specifică permisiunile (`mode_t`) la crearea unui fișier nou (`O_CREAT`).
- **`read` / `write`**: Cele mai importante funcții I/O. Direcționează operațiile de citire sau scriere pe file descriptori către syscall-urile standard (0 și 1), întorcând numărul de octeți procesați sau completând `errno`.
- **`puts`**: Simplifică afișarea textului la consolă. Apelează în fundal direct syscall-ul de `write` pe descriptorul standard de ieșire (`stdout` / 1), scriind mai întâi șirul propriu-zis urmat de caracterul linie nouă (`\n`).
- **`lseek`**: Permite mutarea cursorului de citire/scriere (offset) într-un fișier deschis.
- **`truncate` / `ftruncate`**: Trunchiază sau extinde un fișier la o anumită dimensiune exactă, primind fie o cale textuală (syscall 76), fie direct file descriptor-ul (syscall 77).
- **`stat` / `fstat`**: Interoghează sistemul de fișiere pentru a obține metadatele detaliate (dimensiune, mod, timestamp-uri) prin intermediul pointer-ului către structura `stat` pasată ca parametru.

### 4. **Timp și Controlul Proceselor**
- **`nanosleep`**: Un wrapper direct peste apelul de sistem 35. Primește două structuri `timespec` (cerința de somn și restul) și întrerupe execuția curentă pentru un număr extrem de precis de nanosecunde.
- **`sleep`**: Folosește intern funcția `nanosleep` pe care tocmai o implementează, creând instanțe de structuri `timespec` completate strict cu secunde. Oferă astfel programatorului o variantă mai prietenoasă de "pauză".
- **`exit`**: Nu face altceva decât să invoce direct syscall-ul `__NR_exit`, predând codul de finalizare către sistemul de operare și provocând închiderea controlată a procesului.