#include <advanlys.h>
#include <analysis.h>
#include "toolbox.h"
#include <utility.h>
#include <stdlib.h>
#include <formatio.h>
#include <ansi_c.h>
#include <cvirte.h>		
#include <userint.h>
#include <formatio.h>
#include "PRUIR.h"

//==============================================================================
// Constants
#define SAMPLE_RATE		0
#define NPOINTS			1
#define NUM_INTERV       10
#define WINDOW_SIZE      50
#define BIN_COUNT        50

//==============================================================================
// Global variables
int waveInfo[2];                // waveInfo[0] = sampleRate, waveInfo[1] = number of elements
double sampleRate = 0.0;
int npoints = 0;
double *waveData = NULL;
int binCount = BIN_COUNT;
int filterType = 0; // 0 = Mediere  1 = Ordin I
double alpha = 0.4;
int currentSecond = 0;
int showFullSignal = 1; // 1 = la inceput arata tot, 0 = arata doar o secunda
double *anvelope=0;
int plotanv=0;
int plotanv1=0;
static int mainPanel = 0;
static int freqPanel = 0;
int samplesPerChannel = 1024;
double* convertedSpectrum = 0;
double freqPeak, powerPeak, df;
double* filtWindSignal = 0;
double* convertedSpectrum1 = 0;
double freqPeak1, powerPeak1, df1;
int startInt, stopInt;
double* filtSignal = 0;
double ripple = 0.1;
//==============================================================================
// Function prototypes
double GetMinValue(double *data, int n);
double GetMaxValue(double *data, int n);
int GetMinIndex(double *data, int n);
int GetMaxIndex(double *data, int n);
double CalculateDispersion(double* data, int n);
int CountZeroCrossings(double* data, int n);
void CalculateHistogram(double* data, int n, int* bins, int binCount, double min, double max);
void PlotHistogram(int panel, int control, int* bins, int binCount, double min, double max);
void ApplyMovingAverageFilter(double* input, double* output, int n, int windowSize);
void ApplyFirstOrderFilter(double* input, double* output, int n, double alpha);
void CalculateEnvelope(double* data, int n, int windowSize, double* upperEnv, double* lowerEnv);
void FreeMemoryResources(void);
int CheckFileExists(const char* filename);
void ProcessAndDisplayData(int panel);
int ComputePowerSpectrum(double inputArray[], unsigned int numberOfElements, double samplingRate, double convertedSpectrum[], double *frequencyInterval, double *powerPeak, double *freqPeak);
int GenerateEquiRippleBPF(double lowFreq, double highFreq, double sampleRate, int numCoef, double coeff[]);
void ApplyDerivative(double* input, double* output, int n);
void SaveGraph(char *fileName, int panel, int bitmapID, const char *path, int name_graph);
//==============================================================================
// Main function
int main (int argc, char *argv[])
{
	int error = 0;
	
	nullChk (InitCVIRTE (0, argv, 0));
	errChk(mainPanel = LoadPanel(0, "PRUIR.uir", MAIN_PANEL));
	errChk(freqPanel = LoadPanel(0, "PRUIR.uir", FREQ_PANEL));
	
	errChk (DisplayPanel (mainPanel));
	errChk (RunUserInterface ());
	
Error:
	if (mainPanel > 0)
		DiscardPanel(mainPanel);
	return 0;
	/*
	if (InitCVIRTE (0, argv, 0) == 0)
		return -1;
	if ((mainPanel = LoadPanel (0, "interfata.uir", MAIN_PANEL)) < 0)
		return -1;
	
	if ((freqPanel = LoadPanel (0, "interfata.uir", FREQ_PANEL)) < 0)
		return -1;
	
	DisplayPanel (mainPanel);
	RunUserInterface ();
	if (mainPanel > 0)
		DiscardPanel (mainPanel);
	return 0;
	*/
}

//==============================================================================
// Callback functions Etapa 1

int CVICALLBACK OnLoadButtonCB(int panel, int control, int event,
							   void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
			// executare script python
			LaunchExecutable("python main.py");
			Delay(4);
			
			if (!CheckFileExists("wafeInfo.txt")) {
				MessagePopup("Error", "wafeInfo.txt not found!");
				break;
			}
			if (!CheckFileExists("waveData.txt")) {
				MessagePopup("Error", "waveData.txt not found!");
				break;
			}
			
			// incarcam sample rate si nr de puncte
			if (FileToArray("wafeInfo.txt", waveInfo, VAL_INTEGER, 2, 1, 
						   VAL_GROUPS_TOGETHER, VAL_GROUPS_AS_COLUMNS, VAL_ASCII) < 0) {
				MessagePopup("Error", "Failed to read waveInfo.txt!");
				break;
			}
			
			sampleRate = waveInfo[SAMPLE_RATE];
			npoints = waveInfo[NPOINTS];
			
			// salvam doar primele 6 secunde
			double duration = (double)npoints / sampleRate;
			if (duration >= 10.0) {
				duration = 6.0;
				npoints = (int)(duration * sampleRate);
			}
			
			// alocam mem pentru wave data
			waveData = (double *)realloc(waveData, npoints * sizeof(double));
			if (waveData == NULL) {
				MessagePopup("Error", "Memory allocation failed!");
				break;
			}
			
			// incarcam wave data 
			if (FileToArray("waveData.txt", waveData, VAL_DOUBLE, npoints, 1,
						   VAL_GROUPS_TOGETHER, VAL_GROUPS_AS_COLUMNS, VAL_ASCII) < 0) {
				MessagePopup("Error", "Failed to read waveData.txt!");
				break;
			}
			
			showFullSignal = 1;
			currentSecond = 0;
			ProcessAndDisplayData(panel);
			
			break;
	}
	
	return 0;
}

int CVICALLBACK OnMainPanell(int panel, int event, void *callbackData,
							 int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_CLOSE:
			FreeMemoryResources();
			QuitUserInterface(0);
			break;
	}
	return 0;
}

int CVICALLBACK Exit (int panel, int control, int event,
					  void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
			QuitUserInterface(0);
			break;
	}
	return 0;
}

int CVICALLBACK OnFilterTypeChanged(int panel, int control, int event,
                                    void *callbackData, int eventData1, int eventData2)
{
    switch (event)
    {
        case EVENT_COMMIT:
            GetCtrlVal(panel, MAIN_PANEL_RING, &filterType);
			 if (filterType == 1) { // doar pentru filtru ordin I
				SetCtrlAttribute(panel, MAIN_PANEL_NUMERICSLIDE, ATTR_DIMMED, 0);
            }else if (filterType == 0) { // doar pentru filtru median
				SetCtrlAttribute(panel, MAIN_PANEL_NUMERICSLIDE, ATTR_DIMMED, 1);
			}else if (filterType == 2) { // doar pentru derivatat
				SetCtrlAttribute(panel, MAIN_PANEL_NUMERICSLIDE, ATTR_DIMMED, 1);
			}
            break;
    }
    return 0;
}

int CVICALLBACK OnAplicaButtonCB(int panel, int control, int event,
                               void *callbackData, int eventData1, int eventData2)
{
    switch (event)
    {
        case EVENT_COMMIT:
			GetCtrlVal(panel, MAIN_PANEL_RING, &filterType);			
            if (filterType == 1) { // doar pentru filtru ordin I
				GetCtrlVal(panel, MAIN_PANEL_NUMERICSLIDE, &alpha);
                ProcessAndDisplayData(panel);
            }else if (filterType == 0) { // doar pentru filtru median
                ProcessAndDisplayData(panel);
			}else if (filterType == 2){ //doar pentru dericata
				ProcessAndDisplayData(panel);
			}
            break;
    }
    return 0;
}

int CVICALLBACK OnPrev(int panel, int control, int event,
                       void *callbackData, int eventData1, int eventData2)
{
    if (event == EVENT_COMMIT && currentSecond > 0) {
        currentSecond--;
        SetCtrlVal(panel, MAIN_PANEL_PANEL_NUMERIC, currentSecond);
        SetCtrlVal(panel, MAIN_PANEL_PANEL_NUMERIC_2, currentSecond+1);
		showFullSignal = 0;
        ProcessAndDisplayData(panel);
    }
    return 0;
}

int CVICALLBACK OnNext(int panel, int control, int event,
                       void *callbackData, int eventData1, int eventData2)
{
    int totalSeconds = (int)(npoints / sampleRate);
    if (event == EVENT_COMMIT && currentSecond < totalSeconds - 1) {
        currentSecond++;
        SetCtrlVal(panel, MAIN_PANEL_PANEL_NUMERIC, currentSecond);
        SetCtrlVal(panel, MAIN_PANEL_PANEL_NUMERIC_2, currentSecond+1);
		showFullSignal = 0;
        ProcessAndDisplayData(panel);
    }
    return 0;
}

int CVICALLBACK OnSkeKurtButtonCB (int panel, int control, int event,
							 void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
			
			int n=256;
			double data[256]={0}, skewness, kurtosis;
			for(int i=0;i<256;++i)
				data[i]=waveData[i];
			Moment(data, n, 3, &skewness);
			Moment(data, n, 4, &kurtosis); 
			SetCtrlVal(panel,MAIN_PANEL_NUMERIC_SKEWNESS,skewness);
			SetCtrlVal(panel,MAIN_PANEL_NUMERIC_KURTOSIS,kurtosis);
			break;
	}
	return 0;
}

int CVICALLBACK OnAnvelopaButtonCB (int panel, int control, int event,
							 void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
			LaunchExecutable("python anvelopa.py");
			Delay(5);
			if(anvelope)
				free(anvelope);
			anvelope = (double *) calloc(npoints, sizeof(double));
			FileToArray("anvelopaDone.txt", anvelope, VAL_DOUBLE, npoints, 1, VAL_GROUPS_TOGETHER, VAL_GROUPS_AS_COLUMNS, VAL_ASCII);
			
			if(plotanv){
				DeleteGraphPlot(panel,MAIN_PANEL_IDC_GRAPH_RAW_DATA,plotanv,VAL_DELAYED_DRAW);
				plotanv=0;
			}
			
			plotanv=PlotY(panel, MAIN_PANEL_IDC_GRAPH_RAW_DATA, anvelope, npoints, VAL_DOUBLE, VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID, VAL_CONNECTED_POINTS, VAL_BLUE);
			
			if(plotanv1){
				DeleteGraphPlot(panel,MAIN_PANEL_IDC_GRAPH_RAW_DATA,plotanv1,VAL_DELAYED_DRAW);
				plotanv1=0;
			}
			for(int i=0;i<npoints;++i)
				anvelope[i]=-anvelope[i];
			plotanv1=PlotY(panel, MAIN_PANEL_IDC_GRAPH_RAW_DATA, anvelope, npoints, VAL_DOUBLE, VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID, VAL_CONNECTED_POINTS, VAL_GREEN);
		
			break;
	}
	return 0;
}
//==============================================================================
//Callback functions Etapa 2

int CVICALLBACK OnSwitchPanelCB (int panel, int control, int event,
								 void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
			if (panel == mainPanel){
				SetCtrlVal(freqPanel, FREQ_PANEL_BINARYSWITCH, 1);
				DisplayPanel(freqPanel);
				HidePanel(panel);
			}
			else if (panel == freqPanel){
				SetCtrlVal(mainPanel, MAIN_PANEL_BINARYSWITCH, 0);
				DisplayPanel(mainPanel);
				HidePanel(panel);
			}
			break;
	}
	return 0;
}


int CVICALLBACK OnFrequencyPanel (int panel, int event, void *callbackData,
								  int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_GOT_FOCUS:

			break;
		case EVENT_LOST_FOCUS:

			break;
		case EVENT_CLOSE:
			QuitUserInterface(0);
			break;
	}
	return 0;
}

int CVICALLBACK OnSpectruButton(int panel, int control, int event,
                                 void *callbackData, int eventData1, int eventData2)
{
    switch (event)
    {
        case EVENT_COMMIT:

            GetCtrlVal(freqPanel, FREQ_PANEL_IDC_NSAMPLES, &samplesPerChannel);

            convertedSpectrum = (double *)malloc((samplesPerChannel / 2) * sizeof(double));
            if (convertedSpectrum == NULL) {
                MessagePopup("Error", "Alocare memorie esuata pentru convertedSpectrum.");
                return -1;
            }

            ComputePowerSpectrum(waveData, samplesPerChannel, sampleRate, convertedSpectrum, &df, &powerPeak, &freqPeak);

            SetCtrlVal(freqPanel, FREQ_PANEL_POWER_PEAK, powerPeak);
            SetCtrlVal(freqPanel, FREQ_PANEL_FREQ_PEAK, freqPeak);

			DeleteGraphPlot(freqPanel, FREQ_PANEL_INTERV_SPECTRUM_GRAPH, -1, VAL_IMMEDIATE_DRAW);
            PlotWaveform(freqPanel, FREQ_PANEL_INTERV_SPECTRUM_GRAPH, convertedSpectrum, samplesPerChannel / 2, VAL_DOUBLE, 1.0, 0.0, 0.0, df, 
                         VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID, VAL_CONNECTED_POINTS, VAL_GREEN);

			if (filtWindSignal){
				convertedSpectrum1 = (double *)malloc((samplesPerChannel / 2) * sizeof(double));
				if (convertedSpectrum1 == NULL) {
	                MessagePopup("Error", "Alocare memorie esuata pentru convertedSpectrum1.");
	                return -1;
	            }
				ComputePowerSpectrum(filtWindSignal, samplesPerChannel, sampleRate, convertedSpectrum1, &df1, &powerPeak1, &freqPeak1);
				SetCtrlVal(freqPanel, FREQ_PANEL_POWER_PEAK1, powerPeak1);
	            SetCtrlVal(freqPanel, FREQ_PANEL_FREQ_PEAK1, freqPeak1);
				DeleteGraphPlot(freqPanel, FREQ_PANEL_SPECTRUM_FILT_GRAPH, -1, VAL_IMMEDIATE_DRAW);
	            PlotWaveform(freqPanel, FREQ_PANEL_SPECTRUM_FILT_GRAPH, convertedSpectrum1, samplesPerChannel / 2, VAL_DOUBLE, 1.0, 0.0, 0.0, df, 
	                         VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID, VAL_CONNECTED_POINTS, VAL_GREEN);
			}
			free(convertedSpectrum);
			free(convertedSpectrum1);
            break;
    }
    return 0;
}

int CVICALLBACK OnInterval(int panel, int control, int event,
                            void *callbackData, int eventData1, int eventData2)
{
	char fileName[256];
	int bitmapID=0;
	int filterType, windowType;
    switch (event)
    {
        case EVENT_COMMIT:
			GetCtrlVal(freqPanel, FREQ_PANEL_WINDOW_TYPE, &windowType);
			GetCtrlVal(freqPanel, FREQ_PANEL_FILTER_TYPE, &filterType);
            GetCtrlVal(freqPanel, FREQ_PANEL_START, &startInt);
            GetCtrlVal(freqPanel, FREQ_PANEL_STOP, &stopInt);
			
            if (startInt == 0) {
                SetCtrlAttribute(freqPanel, FREQ_PANEL_PREV_BUTTON, ATTR_DIMMED, 1);
            } else {
                SetCtrlAttribute(freqPanel, FREQ_PANEL_PREV_BUTTON, ATTR_DIMMED, 0);
            }

            if (stopInt == 6) {
                SetCtrlAttribute(freqPanel, FREQ_PANEL_NEXT_BUTTON, ATTR_DIMMED, 1);
            } else {
                SetCtrlAttribute(freqPanel, FREQ_PANEL_NEXT_BUTTON, ATTR_DIMMED, 0);
            }

            if (control == FREQ_PANEL_NEXT_BUTTON && stopInt < 6) {
                startInt += 1;
                stopInt += 1;
                SetCtrlVal(freqPanel, FREQ_PANEL_START, startInt);
                SetCtrlVal(freqPanel, FREQ_PANEL_STOP, stopInt);
            }

            if (control == FREQ_PANEL_PREV_BUTTON && startInt > 0) {
                startInt -= 1;
                stopInt -= 1;
                SetCtrlVal(freqPanel, FREQ_PANEL_START, startInt);
                SetCtrlVal(freqPanel, FREQ_PANEL_STOP, stopInt);
            }
			
			DeleteGraphPlot(freqPanel, FREQ_PANEL_INTERV_GRAPH, -1, VAL_IMMEDIATE_DRAW);
			PlotY(freqPanel, FREQ_PANEL_INTERV_GRAPH, waveData + (int)(sampleRate * startInt), sampleRate, VAL_DOUBLE, VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID, VAL_CONNECTED_POINTS, VAL_RED);

			GetCtrlVal(freqPanel, FREQ_PANEL_IDC_NSAMPLES, &samplesPerChannel);

            convertedSpectrum = (double *)malloc((samplesPerChannel / 2) * sizeof(double));
            if (convertedSpectrum == NULL) {
                MessagePopup("Error", "Alocare memorie esuata pentru convertedSpectrum.");
                return -1;
            }
			convertedSpectrum1 = (double *)malloc((samplesPerChannel / 2) * sizeof(double));
            if (convertedSpectrum1 == NULL) {
                MessagePopup("Error", "Alocare memorie esuata pentru convertedSpectrum.");
                return -1;
            }

            ComputePowerSpectrum(waveData+ (int)(sampleRate*startInt), samplesPerChannel, sampleRate, convertedSpectrum, &df, &powerPeak, &freqPeak);

            SetCtrlVal(freqPanel, FREQ_PANEL_POWER_PEAK, powerPeak);
            SetCtrlVal(freqPanel, FREQ_PANEL_FREQ_PEAK, freqPeak);

			DeleteGraphPlot(freqPanel, FREQ_PANEL_INTERV_SPECTRUM_GRAPH, -1, VAL_IMMEDIATE_DRAW);
            PlotWaveform(freqPanel, FREQ_PANEL_INTERV_SPECTRUM_GRAPH, convertedSpectrum, samplesPerChannel / 2, VAL_DOUBLE, 1.0, 0.0, 0.0, df, 
                         VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID, VAL_CONNECTED_POINTS, VAL_GREEN);
       

			// salvare grafic spectru 
			SaveGraph(fileName, freqPanel, bitmapID, "spectru\\spectru_in_intervalul", FREQ_PANEL_INTERV_SPECTRUM_GRAPH);
			
			if (filtSignal){
				DeleteGraphPlot(freqPanel, FREQ_PANEL_FILT_GRAPH, -1, VAL_IMMEDIATE_DRAW);
	            PlotY(freqPanel, FREQ_PANEL_FILT_GRAPH, filtSignal + (int)(startInt * sampleRate),
                  	sampleRate, VAL_DOUBLE, VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID, VAL_CONNECTED_POINTS, VAL_BLUE);
				
				if(filterType == 0){   //Filtru EquiRipple Band-Pass
					SaveGraph(fileName, freqPanel, bitmapID, "semnal_filtrat\\semnal_filtrat_EquiRipple_in_intervalul", FREQ_PANEL_FILT_GRAPH);
				}else if(filterType == 1){   //Filtru Eliptic Trece-Band
					SaveGraph(fileName, freqPanel, bitmapID, "semnal_filtrat\\semnal_filtrat_Eliptic_in_intervalul", FREQ_PANEL_FILT_GRAPH);
				}
			
			}
			
			if (filtWindSignal){
				DeleteGraphPlot(freqPanel, FREQ_PANEL_FILT_WIND_GRAPH, -1, VAL_IMMEDIATE_DRAW);
				PlotY(freqPanel, FREQ_PANEL_FILT_WIND_GRAPH, filtWindSignal + (int)(startInt * sampleRate), sampleRate, VAL_DOUBLE, VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID, VAL_CONNECTED_POINTS, VAL_RED);
				
				if(windowType == 0){   //Dreptunghiulara
					SaveGraph(fileName, freqPanel, bitmapID, "semnal_filtrat_ferestruit\\semnal_filtrat_ferestruit_Dreptunghi_in_intervalul", FREQ_PANEL_FILT_WIND_GRAPH);
				}else if(windowType == 1){   //Flat-Top
					SaveGraph(fileName, freqPanel, bitmapID, "semnal_filtrat_ferestruit\\semnal_filtrat_ferestruit_FlatTop_in_intervalul", FREQ_PANEL_FILT_WIND_GRAPH);
				}
				
				ComputePowerSpectrum(filtWindSignal+ (int)(sampleRate*startInt) , samplesPerChannel, sampleRate, convertedSpectrum1, &df1, &powerPeak1, &freqPeak1);
				SetCtrlVal(freqPanel, FREQ_PANEL_POWER_PEAK1, powerPeak1);
	        	SetCtrlVal(freqPanel, FREQ_PANEL_FREQ_PEAK1, freqPeak1);
				DeleteGraphPlot(freqPanel, FREQ_PANEL_SPECTRUM_FILT_GRAPH, -1, VAL_IMMEDIATE_DRAW);
            	PlotWaveform(freqPanel, FREQ_PANEL_SPECTRUM_FILT_GRAPH, convertedSpectrum1, samplesPerChannel / 2, VAL_DOUBLE, 1.0, 0.0, 0.0, df, 
                         VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID, VAL_CONNECTED_POINTS, VAL_GREEN);
				
				//salvare spectru filtrat
				SaveGraph(fileName, freqPanel, bitmapID, "spectru_filtrat\\spectru_in_intervalul", FREQ_PANEL_SPECTRUM_FILT_GRAPH);
			}
            free(convertedSpectrum);
			free(convertedSpectrum1);
            break;
    }
    return 0;
}

int CVICALLBACK OnFilterButton(int panel, int control, int event,
                               void *callbackData, int eventData1, int eventData2)
{
    int filterType, windowType;
    
    switch (event)
    {
        case EVENT_COMMIT:
            GetCtrlVal(freqPanel, FREQ_PANEL_IDC_NSAMPLES, &samplesPerChannel);
            GetCtrlVal(freqPanel, FREQ_PANEL_FILTER_TYPE, &filterType);
            
            // Alocare memorie pentru semnalul filtrat
            filtSignal = (double *)calloc(npoints, sizeof(double));
            if (filtSignal == NULL)
            {
                MessagePopup("Error", "Alocare memorie esuata pentru filtSignal.");
                return -1;
            }
            
            // calcul al frecventelor raportate la Nyquist
            double nyquist = sampleRate / 2.0;
            double lowFreq = nyquist / 5.0;    // 1/5 din spectrul util (0-nyquist)
            double highFreq = nyquist * 3.0 / 5.0; // 3/5 din spectrul util
			SetCtrlVal(freqPanel, FREQ_PANEL_SPECT_15, lowFreq);
            SetCtrlVal(freqPanel, FREQ_PANEL_SPECT_35, highFreq);
            
            switch (filterType)
            {
                case 0:  // Filtru EquiRipple Band-Pass
                {
                    int numCoef = 64;
                    double *coeff = (double *)calloc(numCoef, sizeof(double));
                    double *state = (double *)calloc(numCoef, sizeof(double));
                    
                    if (!coeff || !state) {
                        MessagePopup("Error", "Alocare memorie esuata!");
                        if (coeff) free(coeff);
                        if (state) free(state);
                        return -1;
                    }

                    if (GenerateEquiRippleBPF(lowFreq, highFreq, sampleRate, numCoef, coeff) == 0)
                    {
                        FIRFiltering(waveData, npoints, coeff, state, numCoef, filtSignal);
                    }

                    free(coeff);
                    free(state);
                    break;
                }

                case 1:  // Filtru Eliptic Trece-Banda
                {
                    
                    int bandOrder = 5;
                    Elp_BPF(waveData, npoints, sampleRate, lowFreq, highFreq, 0.1, 40.0, bandOrder, filtSignal);
                    break;
                }
            }
            
            // Afisare semnal filtrat pe grafic
            DeleteGraphPlot(freqPanel, FREQ_PANEL_FILT_GRAPH, -1, VAL_IMMEDIATE_DRAW);
            GetCtrlVal(freqPanel, FREQ_PANEL_START, &startInt);
            GetCtrlVal(freqPanel, FREQ_PANEL_STOP, &stopInt);
            
            PlotY(freqPanel, FREQ_PANEL_FILT_GRAPH, filtSignal + (int)(startInt * sampleRate),
                  sampleRate, VAL_DOUBLE, VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID, VAL_CONNECTED_POINTS, VAL_BLUE);

            // Ferestruire------------------------------------------
            GetCtrlVal(freqPanel, FREQ_PANEL_WINDOW_TYPE, &windowType);
            double* window1 = (double*)calloc(samplesPerChannel, sizeof(double));
            for (int i=0; i<samplesPerChannel; i++)
                window1[i] = 1.0;
            
            filtWindSignal = (double*)calloc(npoints, sizeof(double));
            for (int i=0; i<npoints; i++)
                filtWindSignal[i] = filtSignal[i];
            
            switch (windowType)
            {
                case 0: // Dreptunghi
                    break;

                case 1: // FlatTop
                    FlatTopWin(window1, samplesPerChannel);
                    FlatTopWin(filtWindSignal, npoints);
                    break;
            }
            
            DeleteGraphPlot(freqPanel, FREQ_PANEL_WIND_GRAPH, -1, VAL_IMMEDIATE_DRAW);
            PlotY(freqPanel, FREQ_PANEL_WIND_GRAPH, window1, samplesPerChannel, VAL_DOUBLE,
                  VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID, VAL_CONNECTED_POINTS, VAL_RED);
            
            DeleteGraphPlot(freqPanel, FREQ_PANEL_FILT_WIND_GRAPH, -1, VAL_IMMEDIATE_DRAW);
            PlotY(freqPanel, FREQ_PANEL_FILT_WIND_GRAPH, filtWindSignal + (int)(startInt * sampleRate),
                  sampleRate, VAL_DOUBLE, VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID, VAL_CONNECTED_POINTS, VAL_RED);
			
            break;
    }
    return 0;
}


//==============================================================================
// Utility functions implementation Etapa 1


double GetMinValue(double *data, int n)
{
	if (n <= 0 || data == NULL) return 0.0;
	
	double min = data[0];
	for (int i = 1; i < n; i++) {
		if (data[i] < min)
			min = data[i];
	}
	return min;
}

double GetMaxValue(double *data, int n)
{
	if (n <= 0 || data == NULL) return 0.0;
	
	double max = data[0];
	for (int i = 1; i < n; i++) {
		if (data[i] > max)
			max = data[i];
	}
	return max;
}

int GetMinIndex(double *data, int n)
{
	if (n <= 0 || data == NULL) return 0;
	
	double min = data[0];
	int index = 0;
	
	for (int i = 1; i < n; i++) {
		if (data[i] < min) {
			min = data[i];
			index = i;
		}
	}
	return index;
}

int GetMaxIndex(double *data, int n)
{
	if (n <= 0 || data == NULL) return 0;
	
	double max = data[0];
	int index = 0;
	
	for (int i = 1; i < n; i++) {
		if (data[i] > max) {
			max = data[i];
			index = i;
		}
	}
	return index;
}

double CalculateDispersion(double* data, int n)
{
	if (n <= 0 || data == NULL) return 0.0;
	
	double mean = 0.0, dispersion = 0.0;
	Mean(data, n, &mean);
	
	for (int i = 0; i < n; i++) {
		dispersion += (data[i] - mean) * (data[i] - mean);
	}
	
	return dispersion / n;
}

int CountZeroCrossings(double* data, int n)
{
	if (n <= 1 || data == NULL) return 0;
	
	int crossings = 0;
	
	for (int i = 1; i < n; i++) {
		if ((data[i-1] < 0 && data[i] >= 0) || (data[i-1] >= 0 && data[i] < 0)) {
			crossings++;
		}
	}
	
	return crossings;
}

void CalculateHistogram(double* data, int n, int* bins, int binCount, double min, double max)
{
	if (n <= 0 || data == NULL || bins == NULL) return;
	
	double binWidth = (max - min) / binCount;
	
	// Initialize bins
	for (int i = 0; i < binCount; i++) {
		bins[i] = 0;
	}
	
	// Fill bins
	for (int i = 0; i < n; i++) {
		double value = data[i];
		if (value >= min && value < max) {
			int binIndex = (int)((value - min) / binWidth);
			if (binIndex >= 0 && binIndex < binCount) {
				bins[binIndex]++;
			}
		} else if (value == max) {
			bins[binCount - 1]++;
		}
	}
}

void PlotHistogram(int panel, int control, int* bins, int binCount, double min, double max)
{
	if (bins == NULL) return;
	
	double binWidth = (max - min) / binCount;
	double* binCenters = (double*)malloc(binCount * sizeof(double));
	
	if (binCenters == NULL) return;
	
	for (int i = 0; i < binCount; i++) {
		binCenters[i] = min + (i + 0.5) * binWidth;
	}
	
	PlotXY(panel, control, binCenters, bins, binCount, 
		   VAL_DOUBLE, VAL_INTEGER, VAL_VERTICAL_BAR, 
		   VAL_SOLID, VAL_SOLID_SQUARE, 1, VAL_RED);
	
	free(binCenters);
}

void ApplyMovingAverageFilter(double* input, double* output, int n, int windowSize)
{
	if (n <= 0 || input == NULL || output == NULL || windowSize < 1) return;
	
	int halfWindow = windowSize / 2;
	
	for (int i = 0; i < n; i++) {
		double sum = 0.0;
		int count = 0;
		
		for (int j = i - halfWindow; j <= i + halfWindow; j++) {
			if (j >= 0 && j < n) {
				sum += input[j];
				count++;
			}
		}
		
		output[i] = (count > 0) ? sum / count : input[i];
	}
}

void ApplyFirstOrderFilter(double* input, double* output, int n, double alpha)
{
	if (n <= 0 || input == NULL || output == NULL || alpha < 0 || alpha > 1) return;
	
	output[0] = input[0];
	
	for (int i = 1; i < n; i++) {
		output[i] = alpha * input[i] + (1 - alpha) * output[i-1];
	}
}


void ApplyDerivative(double* input, double* output, int n) {
    if (n <= 1 || input == NULL || output == NULL) return;

    for (int i = 0; i < n - 1; i++) {
        output[i] = (input[i + 1] - input[i]) * sampleRate;
    }
    output[n - 1] = output[n - 2];
}


void FreeMemoryResources(void)
{
	if (waveData != NULL) {
		free(waveData);
		waveData = NULL;
	}
}

int CheckFileExists(const char* filename)
{
	FILE* file = fopen(filename, "r");
	if (file != NULL) {
		fclose(file);
		return 1;
	}
	return 0;
}

void ProcessAndDisplayData(int panel)
{
    if (waveData == NULL || npoints <= 0) return;
	char fileName[256];
	int bitmapID=0;
	int startIndex, endIndex, segmentLength;
    double* segment;

    if (showFullSignal) {
        startIndex = 0;
        endIndex = npoints;
        segmentLength = npoints;
        segment = waveData;
    } else {
        startIndex = currentSecond * (int)sampleRate;
        endIndex = startIndex + (int)sampleRate;
        if (endIndex > npoints) endIndex = npoints;
        segmentLength = endIndex - startIndex;
        segment = &waveData[startIndex];
    }
	//Grafice pentru intervalul complet de timp
    DeleteGraphPlot(panel, MAIN_PANEL_IDC_GRAPH_RAW_DATA, -1, VAL_IMMEDIATE_DRAW);
    PlotY(panel, MAIN_PANEL_IDC_GRAPH_RAW_DATA, waveData, npoints,
          VAL_DOUBLE, VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID,
          VAL_CONNECTED_POINTS, VAL_RED);
	
    DeleteGraphPlot(freqPanel, FREQ_PANEL_IDC_GRAPH_RAW_DATA, -1, VAL_IMMEDIATE_DRAW);
	PlotY(freqPanel, FREQ_PANEL_IDC_GRAPH_RAW_DATA, waveData, npoints,
          VAL_DOUBLE, VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID,
          VAL_CONNECTED_POINTS, VAL_RED);
	
	//Grafice pentru intervalul de 1 sec
	if(!showFullSignal){
		DeleteGraphPlot(panel, MAIN_PANEL_IDC_GRAPH_RAW_DATA_4, -1, VAL_IMMEDIATE_DRAW);
	    PlotY(panel, MAIN_PANEL_IDC_GRAPH_RAW_DATA_4, segment, segmentLength,
	          VAL_DOUBLE, VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID,
	          VAL_CONNECTED_POINTS, VAL_RED);
		
	    DeleteGraphPlot(freqPanel, FREQ_PANEL_INTERV_GRAPH, -1, VAL_IMMEDIATE_DRAW);
		PlotY(freqPanel, FREQ_PANEL_INTERV_GRAPH, segment, segmentLength,
	          VAL_DOUBLE, VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID,
	          VAL_CONNECTED_POINTS, VAL_RED);
		// salvare grafic semnal original pe interv de 1 sec
		SaveGraph(fileName, mainPanel, bitmapID, "semnal_original\\semnal_in_intervalul", MAIN_PANEL_IDC_GRAPH_RAW_DATA_4);
		
	}
	
    double minVal = GetMinValue(segment, segmentLength);
    double maxVal = GetMaxValue(segment, segmentLength);
    double minIndex = GetMinIndex(segment, segmentLength) + startIndex;
    double maxIndex = GetMaxIndex(segment, segmentLength) + startIndex;
    double dispersion = CalculateDispersion(segment, segmentLength);
    double zeroCrossings = CountZeroCrossings(segment, segmentLength);
    double median, mean;
    Median(segment, segmentLength, &median);
    Mean(segment, segmentLength, &mean);

    SetCtrlVal(panel, MAIN_PANEL_NUMERIC_7, minIndex);
    SetCtrlVal(panel, MAIN_PANEL_NUMERIC, minVal);
    SetCtrlVal(panel, MAIN_PANEL_NUMERIC_8, maxIndex);
    SetCtrlVal(panel, MAIN_PANEL_NUMERIC_2, maxVal);
    SetCtrlVal(panel, MAIN_PANEL_NUMERIC_3, median);
    SetCtrlVal(panel, MAIN_PANEL_NUMERIC_4, dispersion);
    SetCtrlVal(panel, MAIN_PANEL_NUMERIC_5, mean);
    SetCtrlVal(panel, MAIN_PANEL_NUMERIC_6, zeroCrossings);

    int* histogramBins = (int*)calloc(BIN_COUNT, sizeof(int));
    if (histogramBins != NULL) {
        CalculateHistogram(segment, segmentLength, histogramBins, BIN_COUNT, minVal, maxVal);
        PlotHistogram(panel, MAIN_PANEL_IDC_GRAPH_RAW_DATA_2, histogramBins, BIN_COUNT, minVal, maxVal);
        free(histogramBins);
    }

    double* filteredData = (double*)calloc(segmentLength, sizeof(double));
    if (filteredData != NULL) {
        if (filterType == 0) {
            ApplyMovingAverageFilter(segment, filteredData, segmentLength, WINDOW_SIZE);
			
			// salvare grafic filtru median pe interv de 1 sec
			SaveGraph(fileName, mainPanel, bitmapID, "semnal_median\\semnal_in_intervalul", MAIN_PANEL_IDC_GRAPH_RAW_DATA_3);
			
        } else if (filterType == 1) {
            ApplyFirstOrderFilter(segment, filteredData, segmentLength, alpha);
			
			// salvare grafic filtru de ordin 1 pe interv de 1 sec
			SaveGraph(fileName, mainPanel, bitmapID, "semnal_ordin1\\semnal_in_intervalul", MAIN_PANEL_IDC_GRAPH_RAW_DATA_3);
			
        } else {
			ApplyDerivative(segment, filteredData, segmentLength);
			
			// salvare grafic derivata pe interv de 1 sec
			SaveGraph(fileName, mainPanel, bitmapID, "semnal_derivat\\semnal_in_intervalul", MAIN_PANEL_IDC_GRAPH_RAW_DATA_3);
			
		}
        DeleteGraphPlot(panel, MAIN_PANEL_IDC_GRAPH_RAW_DATA_3, -1, VAL_IMMEDIATE_DRAW);
        PlotY(panel, MAIN_PANEL_IDC_GRAPH_RAW_DATA_3, filteredData, segmentLength,
              VAL_DOUBLE, VAL_THIN_LINE, VAL_EMPTY_SQUARE, VAL_SOLID,
              VAL_CONNECTED_POINTS, VAL_GREEN);
        free(filteredData);
    }
}

//--------------------------------------------------------------------------------------------
//Utility functions implementation Etapa 2

void SaveGraph(char *fileName, int panel, int bitmapID, const char *path, int name_graph){
	int year, month, day;
	int hour, minute, second;

    GetSystemDate(&month, &day, &year);
    GetSystemTime(&hour, &minute, &second);
	
	if(panel == mainPanel){
		sprintf(fileName,"%s_%d_%d_%04d-%02d-%02d_%02d-%02d-%02d.jpg",path, currentSecond, currentSecond+1, year, month, day, hour, minute, second);
		GetCtrlDisplayBitmap(panel, name_graph, 1, &bitmapID);
		SaveBitmapToJPEGFile(bitmapID, fileName, JPEG_PROGRESSIVE, 100);
		DiscardBitmap(bitmapID);
	}else if(panel == freqPanel){
		sprintf(fileName,"%s_%d_%d_%04d-%02d-%02d_%02d-%02d-%02d.jpg",path, startInt, stopInt, year, month, day, hour, minute, second);
		GetCtrlDisplayBitmap(panel, name_graph, 1, &bitmapID);
		SaveBitmapToJPEGFile(bitmapID, fileName, JPEG_PROGRESSIVE, 100);
		DiscardBitmap(bitmapID);
	}
}

int ComputePowerSpectrum(double inputArray[], unsigned int numberOfElements, double samplingRate, 
                         double convertedSpectrum[], double *frequencyInterval, double *powerPeak, double *freqPeak)
{
    WindowConst windConst;
    ScaledWindowEx(inputArray, numberOfElements, RECTANGLE, 0, &windConst);

    // Cream spectrul de putere
    double* autoSpectrum = malloc(numberOfElements / 2 * sizeof(double));
    AutoPowerSpectrum(inputArray, numberOfElements, 1.0 / samplingRate, autoSpectrum, frequencyInterval);
    
    // Estimam frecventa si puterea la varf
    PowerFrequencyEstimate(autoSpectrum, numberOfElements / 2, -1.0, windConst, *frequencyInterval, 7, freqPeak, powerPeak);
    
    // Convertim spectrul in VRMS
    char unitString[32] = "V";
    SpectrumUnitConversion(autoSpectrum, numberOfElements / 2, SPECTRUM_POWER, SCALING_MODE_LINEAR, 
                           DISPLAY_UNIT_VRMS, *frequencyInterval, windConst, convertedSpectrum, unitString);
    
    free(autoSpectrum);
    return 0;
}

int GenerateEquiRippleBPF(double lowFreq, double highFreq, double sampleRate, int numCoef, double coeff[])
{
    // Verificari 
    double nyquist = sampleRate / 2.0;
    if (lowFreq <= 0 || highFreq <= lowFreq || highFreq >= nyquist) {
        char errorMsg[256];
        sprintf(errorMsg, "Frecvente invalide: low=%.1f, high=%.1f, nyquist=%.1f", 
                lowFreq, highFreq, nyquist);
        MessagePopup("Error", errorMsg);
        return -1;
    }

    // Definirea benzilor pentru filtrul trece-band
    double f1 = lowFreq * 0.9;
    if (f1 < 0) f1 = 0.1; // ca sa nu devina negativ
    
    double f2 = lowFreq;
    double f3 = highFreq;
    
    double f4 = highFreq * 1.1;
    if (f4 >= nyquist) {
        f4 = nyquist * 0.99; 
    }
    
    double delta;
    int err;
    
    // Apelarea functiei EquiRpl_BPF pentru generarea coeficientilor
    err = EquiRpl_BPF(sampleRate, f1, f2, f3, f4, numCoef, coeff, &delta);
    
    if (err != 0) {
        char errorMsg[256];
        sprintf(errorMsg, "Eroare EquiRpl_BPF: %d. Frecvente: f1=%.1f, f2=%.1f, f3=%.1f, f4=%.1f", 
                err, f1, f2, f3, f4);
        MessagePopup("Error", errorMsg);
        return -1;
    }
    
    return 0; 
}