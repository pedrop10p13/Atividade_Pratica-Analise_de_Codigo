#include <time.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define N_AMOSTRAS 20000
#define CLASSES 10

int *alocarMemoria(int *const, int);
int randn(void);
int soma12(void);
void preencherVetorOriginal(int *const p, int pos_inicial, int t, int i, int q, int (*fg)(void));
void preencherVetorCorrigida(int *const p, int pos_inicial, int t, int i, int q, int (*fg)(void));
void preencherDireto(int *const p, int t, int (*fg)(void));
void exibirHistograma(const int *const v, int n, int classes);

int main(void) {
    srand(time(NULL));

    int *px = alocarMemoria(NULL, N_AMOSTRAS);

    puts("=== 1. Teste com rand() direto (esperado: plano/uniforme) ===");
    preencherDireto(px, N_AMOSTRAS, rand);
    exibirHistograma(px, N_AMOSTRAS, CLASSES);

    puts("\n=== 2. Teste com soma12() direto (esperado: sino/gaussiana) ===");
    preencherDireto(px, N_AMOSTRAS, soma12);
    exibirHistograma(px, N_AMOSTRAS, CLASSES);

    puts("\n=== 3. Auditoria: preencherVetor ORIGINAL com randn (fg() % q) ===");
    preencherVetorOriginal(px, 0, N_AMOSTRAS, 0, 10, randn);
    exibirHistograma(px, N_AMOSTRAS, CLASSES);

    puts("\n=== 4. Verificacao: preencherVetor CORRIGIDA com randn (escala linear) ===");
    preencherVetorCorrigida(px, 0, N_AMOSTRAS, 0, 10, randn);
    exibirHistograma(px, N_AMOSTRAS, CLASSES);

    free(px);
    return 0;
}

int *alocarMemoria(int *const p, int t) {
    int *pr = (int *) realloc(p, t * sizeof(int));
    if (!pr) {
        puts("Nao ha memoria disponivel.");
        exit(1);
    }
    return pr;
}

int randn(void) {
    static int tem_reserva = 0;
    static double reserva;
    double z;

    if (tem_reserva) {
        tem_reserva = 0;
        z = reserva;
    } else {
        double u1, u2, r, ang;
        do {
            u1 = rand() / (RAND_MAX + 1.0);
        } while (u1 <= 0.0);
        u2 = rand() / (RAND_MAX + 1.0);

        r = sqrt(-2.0 * log(u1));
        ang = 2.0 * M_PI * u2;
        z = r * cos(ang);
        reserva = r * sin(ang);
        tem_reserva = 1;
    }

    double v = RAND_MAX / 2.0 + z * (RAND_MAX / 6.0);
    if (v < 0) v = 0;
    if (v > RAND_MAX) v = RAND_MAX;
    return (int) v;
}

int soma12(void) {
    double s = 0.0;
    for (int k = 0; k < 12; k++)
        s += rand() / (RAND_MAX + 1.0);
    return (int)(s / 12.0 * RAND_MAX);
}

void preencherDireto(int *const p, int t, int (*fg)(void)) {
    for (int k = 0; k < t; k++) {
        *(p + k) = fg();
    }
}

void preencherVetorOriginal(int *const p, int pos_inicial, int t, int i, int q, int (*fg)(void)) {
    for (int k = pos_inicial; k < t; k++) {
        *(p + k) = i + fg() % q;
    }
}

void preencherVetorCorrigida(int *const p, int pos_inicial, int t, int i, int q, int (*fg)(void)) {
    for (int k = pos_inicial; k < t; k++) {
        int val = i + (int)((fg() / ((double)RAND_MAX + 1.0)) * q);
        if (val >= i + q) val = i + q - 1;
        *(p + k) = val;
    }
}

void exibirHistograma(const int *const v, int n, int classes) {
    if (n <= 0 || classes <= 0) return;

    int min = *v, max = *v;
    for (int k = 1; k < n; k++) {
        if (*(v + k) < min) min = *(v + k);
        if (*(v + k) > max) max = *(v + k);
    }

    int *cont = (int *) calloc(classes, sizeof(int));
    if (!cont) {
        puts("Erro ao alocar memoria para o histograma.");
        exit(1);
    }

    double largura = (double)(max - min + 1) / classes;
    if (largura <= 0.0) largura = 1.0;

    for (int k = 0; k < n; k++) {
        int c = (int)((*(v + k) - min) / largura);
        if (c >= classes) c = classes - 1;
        if (c < 0) c = 0;
        (*(cont + c))++;
    }

    int max_c = 0;
    for (int c = 0; c < classes; c++) {
        if (*(cont + c) > max_c) max_c = *(cont + c);
    }

    for (int c = 0; c < classes; c++) {
        double lim_inf = min + c * largura;
        double lim_sup = min + (c + 1) * largura;
        int estrelas = (max_c > 0) ? (int)((double)(*(cont + c)) / max_c * 60.0 + 0.5) : 0;

        printf("[%10.1f, %10.1f) | ", lim_inf, lim_sup);
        for (int s = 0; s < estrelas; s++) {
            putchar('*');
        }
        printf(" (%d)\n", *(cont + c));
    }

    free(cont);
}