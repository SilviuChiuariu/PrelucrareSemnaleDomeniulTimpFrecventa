#ifndef PRUIR_UTILS_H
#define PRUIR_UTILS_H

#include <cvirte.h>

// Constante
#define SAMPLE_RATE		0
#define NPOINTS			1
#define WINDOW_SIZE      50
#define BIN_COUNT        50

// Variabile externe (declarate în PRUIR.c)
extern int waveInfo[2];
extern double sampleRate;
extern int npoints;
extern double *waveData;

// Prototipuri functii
double returnMin(double *data, int n);
double returnMax(double *data, int n);
int returnIndexMin(double *data, int n);
int returnIndexMax(double *data, int n);
double CalcDispersion(double* data, int n);
int NumarulZero(double* data, int n);
void calculateHistogram(double* data, int n, int* bins, int binCount, double min, double max);
void plotHistogram(int panel, int control, int* bins, int binCount, double min, double max);
void FiltrarePrinMediere(double* input, double* output, int n, int windowSize);
void FiltrareOrdin1(double* input, double* output, int n, double alpha);
void CalculAnvelopa(double* data, int n, int windowSize, double* anvelopaSup, double* anvelopaInf);
void FreeResources(void);
int CheckFileExists(const char* filename);
void ProcessAndDisplayData(int panel);

#endif