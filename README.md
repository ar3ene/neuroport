# NeuroPort

**NeuroPort is currently a Windows C++ EEG or MEG acquisition and BCI integration platform with multi-device hardware access, real-time signal visualization, channel data management, and extension points for further algorithms.**

## Overview

NeuroPort is a legacy Windows desktop acquisition system for neurophysiological signals. The current codebase is centered on data acquisition, device integration, signal display, channel data storage, and sensor support.

It is suitable as a foundation for building a BCI system, preprocessing, feature extraction, classification, and online decision modules.

This repository should be understood primarily as an acquisition and integration platform. Its value is the hardware access layer, real-time stream management, channel data model, waveform visualization, and recording workflow.

## Key Capabilities

- Windows MFC desktop application for EEG/MEG-style signal acquisition.
- Modular acquisition controller design with multiple hardware backends.
- OpenBCI serial and WiFi acquisition support.
- NI DAQ acquisition support, depending on local NI-DAQmx installation.
- Virtual acquisition backend for development and testing.
- MEG or EEG channel, trial, marker, sensor, and digitizer data structures.
- Real-time waveform display and acquisition status management.
- Recording and serialization of acquisition data.
- Existing engineering hooks suitable for adding more processing pipelines.

## High-Level Architecture

```mermaid
flowchart TB
    subgraph UI["Application UI / MeAcq"]
        App["CMeAcqApp"]
        Dialog["CDlgMeAcqxj"]
        View["CStaticMeAcqViewxj"]
        Setup["Acquisition Setup Dialogs"]
    end

    subgraph Controller["Acquisition Controller"]
        Face["CFaceMeAcqxj"]
        Selector["Driver Selection"]
    end

    subgraph Drivers["Hardware Backends"]
        Virtual["Virtual / Simulated Device"]
        OpenBCISerial["OpenBCI Serial"]
        OpenBCIWifi["OpenBCI WiFi"]
        NI["NI DAQ"]
        Digitizer["Polhemus / NDI Digitizer"]
    end

    subgraph Data["Data Model"]
        Dataset["CMeAcqDataxj"]
        Trial["CMeAcqTrialxj"]
        Channel["CMeAcgChannelxj"]
        Marker["Marker / Trigger Manager"]
        Files["Recording Files"]
    end

    subgraph Display["Visualization"]
        Draw["CAcqDrawxj"]
        Waveform["Real-Time Waveform"]
    end

    App --> Dialog --> View
    View --> Setup
    View --> Face --> Selector
    Selector --> Virtual
    Selector --> OpenBCISerial
    Selector --> OpenBCIWifi
    Selector --> NI
    View --> Digitizer

    Drivers --> Dataset
    Dataset --> Trial --> Channel
    Dataset --> Marker
    Dataset --> Files

    View --> Draw --> Waveform
    Draw --> Trial
```

## Possible Extension Architecture

```mermaid
flowchart LR
    Device["EEG/MEG Device"] --> Driver["Existing Acquisition Driver"]
    Driver --> Buffer["Real-Time Ring Buffer"]
    Buffer --> Preprocess["Preprocessing<br/>Notch / Bandpass / Resample"]
    Preprocess --> Epoch["Epoch Extraction<br/>Stimulus-Aligned Windows"]
    Epoch --> Feature["Feature Extraction<br/>CCA / FBCCA / TRCA"]
    Feature --> Classifier["Classifier<br/>Traditional ML / ONNX / AI Model"]
    Classifier --> Decision["Online Decision<br/>Confidence / Voting / Rejection"]
    Decision --> Output["BCI Command Output"]
    Decision --> Log["Marker / Trial / Report"]

    Stimulus["Stimulus Module<br/>Frequency / Phase / Event Marker"] --> Epoch
    Stimulus --> Log
```

## Suggested Source Layout

```text
NeuroPort/
├── MeAcq/                         # Main MFC application
├── MeAcqControllerDllxj/           # Acquisition controller facade
├── MeAcqDataDllxj/                 # Dataset, trial, channel, marker data model
├── MeAcqDataShowDllxj/             # Real-time signal display
├── MeAcqCtrExgDll/                 # OpenBCI serial acquisition
├── MeAcqCtrOpenBciDll/             # OpenBCI WiFi acquisition
├── MeAcqCtrNiDacxDll/              # NI DAQ acquisition
├── MeAcqCtrSimulateDllxj/          # Simulated acquisition backend
├── PhDigitalAcqDll/                # Digitizer acquisition
├── PhDigitalDataDll/               # Digitizer data model
├── Common*/                        # Shared UI, hardware, sensor, trigger, tool modules
└── README.md
```

## Build Notes

This is a Windows-native C++/MFC codebase.

Expected environment:

- Windows 10/11.
- Visual Studio with the C++ desktop development workload.
- MFC/ATL components installed.
- Vendor SDKs or import libraries required by selected hardware backends.
- NI-DAQmx installed if building or running NI DAQ support.
- OpenBCI-related runtime dependencies if using OpenBCI hardware.
- Missing vendor DLLs may be required at runtime even when the source code compiles.

Open the solution file in Visual Studio, restore missing SDK dependencies, select the correct platform/configuration, and build the main application plus required DLL projects.

## Running

Typical acquisition workflow:

1. Launch the main `MeAcq` application.
2. Select or configure the acquisition hardware.
3. Connect the device.
4. Initialize channels and trial parameters.
5. Start monitoring or recording.
6. View real-time waveforms.
7. Save acquisition data.
8. Export or process recordings for downstream analysis.

## Status

This repository is best treated as a legacy acquisition platform undergoing modernization. Before major feature work, the recommended priorities are:

- Confirm full reproducible build.
- Document all third-party dependencies.
- Separate hardware drivers from UI concerns.
- Introduce a thread-safe streaming interface.
- Add a clean algorithm plugin boundary.
- Add modern data export and automated tests.

## License

License: TBD but strictly non-commercial. The code is not currently open source but may be made available for research or educational use under specific agreements. Contact the maintainers for inquiries.

Before publishing publicly, confirm whether all source files, vendor headers, import libraries, resource files, and bundled binaries can legally be redistributed.
