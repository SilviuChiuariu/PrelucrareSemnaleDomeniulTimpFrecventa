#include "PRUIR_util.h"
#include <advanlys.h>
#include <ansi_c.h>
#include <utility.h>
#include <stdlib.h>
#include <formatio.h>

double returnMin (double *waveData, int npoints){
	double min=waveData[0];
	for(int i=0; i<npoints; i++){
		if(min > waveData[i])
			min=waveData[i];
	}
	return min;
}

int returnIndexMin (double *waveData, int npoints){
	double min=waveData[0];
	int aux=0;
	for(int i=0; i<npoints; i++){
		if(min > waveData[i]){
			min=waveData[i];
			aux=i;
		}
	}
	return aux;
}

double returnMax (double *waveData, int npoints){
	double max=waveData[0];
	for(int i=0; i<npoints; i++){
		if(max < waveData[i])
			max=waveData[i];
	}
	return max;
}

int returnIndexMax (double *waveData, int npoints){
	double max=waveData[0];
	int aux=0;
	for(int i=0; i<npoints; i++){
		if(max < waveData[i]){
			max=waveData[i];
			aux=i;
		}
	}
	return aux;
}

double CalcDispersion(double* waveData, int npoints){
		double media = 0, disper = 0;
		Mean(waveData,npoints,&media);   //calculam media
		for(int i=0; i<npoints; i++){
			disper += (waveData[i]-media)*(waveData[i]-media);	
		}
		disper = disper / npoints;
		return disper;
}

int NumarulZero(double* waveData, int npoints){
	int trecZero=0;	
	for(int i=0; i<npoints-1; i++){
		if((waveData[i]<0 && waveData[i+1]>0) || (waveData[i]>0 && waveData[i+1]<0))
			trecZero++;
	}
	return trecZero;
}

void calculateHistogram(double* waveData, int npoints, int* histogramBins, int binCount, double min, double max) {
    double binWidth = (max - min) / binCount;

    for (int i = 0; i < binCount; i++) {
        histogramBins[i] = 0;
    }

    for (int i = 0; i < npoints; i++) {
        double value = waveData[i];
        if (value >= min && value < max) {
            int binIndex = (int)((value - min) / binWidth);
            histogramBins[binIndex]++;
        } else if (value == max) {
            histogramBins[binCount - 1]++;
        }
    }
}

void plotHistogramWithLabels(int panel, int control, int* histogramBins, int binCount, double min, double max) {
    double binWidth = (max - min) / binCount;
    double* binCenters = (double*)malloc(binCount * sizeof(double));

    for (int i = 0; i < binCount; i++) {
        binCenters[i] = min + (i + 0.5) * binWidth;
    }
	PlotXY(panel, control, binCenters, histogramBins, binCount, VAL_DOUBLE, VAL_INTEGER, VAL_VERTICAL_BAR, VAL_SOLID, VAL_SOLID_SQUARE, 1, VAL_RED);

    free(binCenters);
}

void FiltrarePrinMediere(double* inputData, double* outputData, int npoints, int windowSize) {
	int halfWindow = windowSize/2;
	for(int i=0; i<npoints; i++){
		double sum =0;
		int count =0;
		for(int j=i-halfWindow; j<i+halfWindow; j++){
			if(j>0 && j<npoints){
				sum=sum+inputData[j];
				count++;
			}
		}
		outputData[i] = sum/count;
	}
}

void FiltrareOrdin1(double* inputData, double* outputData, int npoints, double alpha){
	outputData[0]=inputData[0];
	for(int i=1; i<npoints; i++){
		outputData[i] = alpha * inputData[i] + (1-alpha)*outputData[i-1] ;	
	}
}

void CalculAnvelopa(double* waveData, int npoints, int windowSize, double* AnvelopaSup, double* AnvelopaInf) {
    for (int i = 0; i < npoints; i++) {
        double maxVal = waveData[i];
        double minVal = waveData[i];

        for (int j = i; j < i + windowSize && j < npoints; j++) {
            if (waveData[j] > maxVal)
                maxVal = waveData[j];
            if (waveData[j] < minVal)
                minVal = waveData[j];
        }

        AnvelopaSup[i] = maxVal;
        AnvelopaInf[i] = minVal;
    }
}