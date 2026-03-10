Problem Czytelników i Pisarzy
Implementacja problemu synchronizacji czytelników i pisarzy przy użyciu semaforów i pamięci wspóldzielonej.

Koncepcja

Program realizuje N procesów pracujących w dwóch fazach:
- Faza relaksu - proces losowo odpoczywa i może zmienić swoją rolę
- Faza korzystania z czytelni - proces uzyskuje dostęp zgodnie z rolą

Procesy mogą dynamicznie zmieniać role między czytelnikiem a pisarzem w fazie relaksu.

Wykorzystane semafory (4 semafory):
- 0: mut_czyt - mutex chroniący licznik czytelników
- 1: czytelnia - dostęp do czytelni (pisarz wymaga wyłączności)
- 2: wolne_miejsca - licznik dostępnych miejsc na półce
- 3: mut_polka - mutex dla operacji na półce

Pamięć wspóldzielona zawiera:
- czyt_cnt - liczba aktywnych czytelników
- role[N] - role procesów (0=czytelnik, 1=pisarz)
- liczniki[K] - ile czytelników musi przeczytać każde dzieło
- zajete[K] - które sloty zawierają dzieła
- czytal_to[N][K] - która procesy już przeczytały które dzieła

- wej_czyt() - wejście czytelnika do czytelni
- wyj_czyt() - wyjście czytelnika z czytelni
- wej_pis() - wejście pisarza (dostęp wyłączny)
- wyj_pis() - wyjście pisarza
- czeka_na_pub() - czekanie na miejsce na półce
- jest_pis() - zmiana roli na pisarza
- jest_czyt() - zmiana roli na czytelnika

Uruchomienie
```
make
./czypis.out
```

Aby przerwać: Ctrl+C
