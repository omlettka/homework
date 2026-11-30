#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 3233 // 61 * 53

long long mod_exp(long long base, long long exp, long long mod) {
    long long res = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return res;
}

// Функция XOR (та же, что и в 2.1, но принимает длину ключа)
void xor_file(const char *filename, const char *key, int key_len) {
    FILE *f = fopen(filename, "rb");
    if (!f) return;
    FILE *tmp = fopen("temp.tmp", "wb");
    
    int c, i = 0;
    while ((c = fgetc(f)) != EOF) {
        fputc(c ^ key[i % key_len], tmp);
        i++;
    }
    fclose(f); fclose(tmp);
    remove(filename);
    rename("temp.tmp", filename);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Использование:\n");
        printf("  Шифрование: %s -c <файл> <e>\n", argv[0]);
        printf("  Расшифровка: %s -d <файл> <d>\n", argv[0]);
        return 1;
    }

    char mode = argv[1][1]; // 'c' или 'd'
    char *filename = argv[2];
    long long exponent = atoll(argv[3]);
    
    char sym_key[9]; // Симметричный ключ (8 символов + \0)
    sym_key[8] = '\0';

    if (mode == 'c') {
        // === РЕЖИМ ШИФРОВАНИЯ ===
        srand(time(NULL));
        // Генерируем случайный симметричный ключ (символы от 32 до 126)
        for (int i = 0; i < 8; i++) {
            sym_key[i] = (rand() % 95) + 32; 
        }

        printf("Сгенерирован ключ XOR: %s\n", sym_key);

        // 1. Шифруем файл
        xor_file(filename, sym_key, 8);

        // 2. Шифруем сам ключ с помощью RSA и сохраняем в файл "key"
        FILE *f_key = fopen("key", "wb");
        if (!f_key) { printf("Ошибка создания файла key\n"); return 1; }
        
        for (int i = 0; i < 8; i++) {
            // Каждый символ ключа шифруем как число: C = (M^e) mod N
            long long c = mod_exp(sym_key[i], exponent, N);
            fwrite(&c, sizeof(long long), 1, f_key); // Записываем как бинарные данные
        }
        fclose(f_key);
        printf("Ключ зашифрован RSA и сохранен в файл 'key'.\n");

    } else if (mode == 'd') {
        // === РЕЖИМ РАСШИФРОВКИ ===
        // 1. Читаем зашифрованный ключ из файла "key"
        FILE *f_key = fopen("key", "rb");
        if (!f_key) { printf("Ошибка: файл 'key' не найден!\n"); return 1; }

        for (int i = 0; i < 8; i++) {
            long long c;
            if (fread(&c, sizeof(long long), 1, f_key) != 1) {
                printf("Ошибка чтения ключа\n"); return 1;
            }
            // Расшифровываем символ: M = (C^d) mod N
            sym_key[i] = (char)mod_exp(c, exponent, N);
        }
        fclose(f_key);
        
        printf("Расшифрован ключ XOR: %s\n", sym_key);

        // 2. Расшифровываем файл
        xor_file(filename, sym_key, 8);
        printf("Файл успешно расшифрован.\n");
        
    } else {
        printf("Неизвестный режим. Используйте -c или -d\n");
    }

    return 0;
}