/**************************************************************************/
/* LabWindows/CVI User Interface Resource (UIR) Include File              */
/*                                                                        */
/* WARNING: Do not add to, delete from, or otherwise modify the contents  */
/*          of this include file.                                         */
/**************************************************************************/

#include <userint.h>

#ifdef __cplusplus
    extern "C" {
#endif

     /* Panels and Controls: */

#define  FREQ_PANEL                       1       /* callback function: OnFrequencyPanel */
#define  FREQ_PANEL_NEXT_BUTTON           2       /* control type: command, callback function: OnInterval */
#define  FREQ_PANEL_FILT_GRAPH            3       /* control type: graph, callback function: (none) */
#define  FREQ_PANEL_PREV_BUTTON           4       /* control type: command, callback function: OnInterval */
#define  FREQ_PANEL_INTERV_GRAPH          5       /* control type: graph, callback function: (none) */
#define  FREQ_PANEL_SPECTRUM_FILT_GRAPH   6       /* control type: graph, callback function: (none) */
#define  FREQ_PANEL_FILT_WIND_GRAPH       7       /* control type: graph, callback function: (none) */
#define  FREQ_PANEL_COMMANDBUTTON_8       8       /* control type: command, callback function: OnSpectruButton */
#define  FREQ_PANEL_COMMANDBUTTON         9       /* control type: command, callback function: OnFilterButton */
#define  FREQ_PANEL_INTERV_SPECTRUM_GRAPH 10      /* control type: graph, callback function: (none) */
#define  FREQ_PANEL_WIND_GRAPH            11      /* control type: graph, callback function: (none) */
#define  FREQ_PANEL_IDC_GRAPH_RAW_DATA    12      /* control type: graph, callback function: (none) */
#define  FREQ_PANEL_IDC_NSAMPLES          13      /* control type: numeric, callback function: (none) */
#define  FREQ_PANEL_START                 14      /* control type: numeric, callback function: (none) */
#define  FREQ_PANEL_STOP                  15      /* control type: numeric, callback function: (none) */
#define  FREQ_PANEL_BINARYSWITCH          16      /* control type: binary, callback function: OnSwitchPanelCB */
#define  FREQ_PANEL_TEXTMSG_10            17      /* control type: textMsg, callback function: (none) */
#define  FREQ_PANEL_TEXTMSG_15            18      /* control type: textMsg, callback function: (none) */
#define  FREQ_PANEL_TEXTMSG_8             19      /* control type: textMsg, callback function: (none) */
#define  FREQ_PANEL_TEXTMSG_9             20      /* control type: textMsg, callback function: (none) */
#define  FREQ_PANEL_FREQ_PEAK1            21      /* control type: numeric, callback function: (none) */
#define  FREQ_PANEL_TEXTMSG_7             22      /* control type: textMsg, callback function: (none) */
#define  FREQ_PANEL_POWER_PEAK1           23      /* control type: numeric, callback function: (none) */
#define  FREQ_PANEL_TEXTMSG_6             24      /* control type: textMsg, callback function: (none) */
#define  FREQ_PANEL_FREQ_PEAK             25      /* control type: numeric, callback function: (none) */
#define  FREQ_PANEL_SPECT_35              26      /* control type: numeric, callback function: (none) */
#define  FREQ_PANEL_POWER_PEAK            27      /* control type: numeric, callback function: (none) */
#define  FREQ_PANEL_SPECT_15              28      /* control type: numeric, callback function: (none) */
#define  FREQ_PANEL_WINDOW_TYPE           29      /* control type: ring, callback function: (none) */
#define  FREQ_PANEL_FILTER_TYPE           30      /* control type: ring, callback function: (none) */

#define  MAIN_PANEL                       2       /* callback function: OnMainPanell */
#define  MAIN_PANEL_COMMANDBUTTON_7       2       /* control type: command, callback function: OnNext */
#define  MAIN_PANEL_COMMANDBUTTON_6       3       /* control type: command, callback function: OnPrev */
#define  MAIN_PANEL_COMMANDBUTTON_4       4       /* control type: command, callback function: OnAnvelopaButtonCB */
#define  MAIN_PANEL_COMMANDBUTTON_3       5       /* control type: command, callback function: OnSkeKurtButtonCB */
#define  MAIN_PANEL_COMMANDBUTTON_2       6       /* control type: command, callback function: Exit */
#define  MAIN_PANEL_COMMANDBUTTON_5       7       /* control type: command, callback function: OnAplicaButtonCB */
#define  MAIN_PANEL_COMMANDBUTTON         8       /* control type: command, callback function: OnLoadButtonCB */
#define  MAIN_PANEL_IDC_GRAPH_RAW_DATA_4  9       /* control type: graph, callback function: (none) */
#define  MAIN_PANEL_IDC_GRAPH_RAW_DATA_3  10      /* control type: graph, callback function: (none) */
#define  MAIN_PANEL_IDC_GRAPH_RAW_DATA_2  11      /* control type: graph, callback function: (none) */
#define  MAIN_PANEL_IDC_GRAPH_RAW_DATA    12      /* control type: graph, callback function: (none) */
#define  MAIN_PANEL_TEXTMSG               13      /* control type: textMsg, callback function: (none) */
#define  MAIN_PANEL_TEXTMSG_2             14      /* control type: textMsg, callback function: (none) */
#define  MAIN_PANEL_TEXTMSG_4             15      /* control type: textMsg, callback function: (none) */
#define  MAIN_PANEL_TEXTMSG_3             16      /* control type: textMsg, callback function: (none) */
#define  MAIN_PANEL_TEXTMSG_5             17      /* control type: textMsg, callback function: (none) */
#define  MAIN_PANEL_NUMERIC_6             18      /* control type: numeric, callback function: (none) */
#define  MAIN_PANEL_NUMERIC_5             19      /* control type: numeric, callback function: (none) */
#define  MAIN_PANEL_NUMERIC_4             20      /* control type: numeric, callback function: (none) */
#define  MAIN_PANEL_NUMERIC_KURTOSIS      21      /* control type: numeric, callback function: (none) */
#define  MAIN_PANEL_NUMERIC_SKEWNESS      22      /* control type: numeric, callback function: (none) */
#define  MAIN_PANEL_NUMERIC_3             23      /* control type: numeric, callback function: (none) */
#define  MAIN_PANEL_NUMERIC_2             24      /* control type: numeric, callback function: (none) */
#define  MAIN_PANEL_NUMERIC_8             25      /* control type: numeric, callback function: (none) */
#define  MAIN_PANEL_NUMERIC_7             26      /* control type: numeric, callback function: (none) */
#define  MAIN_PANEL_NUMERIC               27      /* control type: numeric, callback function: (none) */
#define  MAIN_PANEL_TEXTMSG_6             28      /* control type: textMsg, callback function: (none) */
#define  MAIN_PANEL_TEXTMSG_7             29      /* control type: textMsg, callback function: (none) */
#define  MAIN_PANEL_TEXTMSG_8             30      /* control type: textMsg, callback function: (none) */
#define  MAIN_PANEL_RING                  31      /* control type: ring, callback function: OnFilterTypeChanged */
#define  MAIN_PANEL_NUMERICSLIDE          32      /* control type: scale, callback function: (none) */
#define  MAIN_PANEL_PANEL_NUMERIC_2       33      /* control type: numeric, callback function: (none) */
#define  MAIN_PANEL_PANEL_NUMERIC         34      /* control type: numeric, callback function: (none) */
#define  MAIN_PANEL_DECORATION            35      /* control type: deco, callback function: (none) */
#define  MAIN_PANEL_BINARYSWITCH          36      /* control type: binary, callback function: OnSwitchPanelCB */


     /* Control Arrays: */

          /* (no control arrays in the resource file) */


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */

int  CVICALLBACK Exit(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnAnvelopaButtonCB(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnAplicaButtonCB(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnFilterButton(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnFilterTypeChanged(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnFrequencyPanel(int panel, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnInterval(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnLoadButtonCB(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnMainPanell(int panel, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnNext(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnPrev(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnSkeKurtButtonCB(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnSpectruButton(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OnSwitchPanelCB(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif