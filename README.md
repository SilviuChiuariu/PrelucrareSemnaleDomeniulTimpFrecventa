# 📊 Signal Processing in Time and Frequency Domains

A signal processing project developed using **C, Python and NI LabWindows/CVI**.

The project processes an audio signal from a `.wav` file and performs different operations in both the **time and frequency domains**, with the processed signals and results displayed graphically.

## 🚀 Features

* WAV signal loading and sampling information extraction
* Signal visualization in the time domain
* Frequency spectrum analysis
* Minimum and maximum value detection
* Minimum and maximum position detection
* Mean and dispersion calculation
* Zero-crossing detection
* Signal histogram generation
* Moving-average filtering
* First-order filtering
* Signal derivative calculation
* Upper and lower envelope calculation
* Hilbert transform for envelope extraction
* Visualization of filtered signals and spectra

## 🔄 Processing Pipeline

The project combines Python and C-based processing.

```text
WAV File
   │
   ▼
Python
   │
   ├── Sampling information
   ├── Signal data
   └── Hilbert transform / envelope
   │
   ▼
Text Data
   │
   ▼
LabWindows/CVI
   │
   ├── Signal analysis
   ├── Filtering
   ├── Statistics
   ├── Histogram
   └── Graphical visualization
```

The C application can launch the Python script, read the generated signal data and display the signal in the graphical interface.

## 🛠️ Technologies

* C
* Python
* NumPy
* SciPy
* NI LabWindows/CVI

## 📁 Main Components

```text
PrelucrareSemnaleDomeniulTimpFrecventa/
├── semnal_original/
├── semnal_derivat/
├── semnal_filtrat/
├── semnal_filtrat_ferestruit/
├── semnal_median/
├── semnal_ordin1/
├── spectru/
├── spectru_filtrat/
│
├── main.py
├── anvelopa.py
├── PR.c
├── PRUIR_util.c
├── PRUIR.h
├── PRUIR.uir
└── APD_PR.prj
```

## ▶️ Running the project

The main application was developed using **NI LabWindows/CVI**.

1. Clone the repository:

```bash
git clone https://github.com/SilviuChiuariu/PrelucrareSemnaleDomeniulTimpFrecventa.git
```

2. Install **Python 3** with the required packages:

```bash
pip install numpy scipy
```

3. Open the LabWindows/CVI project:

```text
APD_PR.prj
```

4. Make sure the input `.wav` file is available to the Python script.

5. Run the project from **LabWindows/CVI**.

The application launches the Python processing script, generates the signal data files, loads them into the C application and displays the processed signal graphically.
