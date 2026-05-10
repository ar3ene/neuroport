
import nidaqmx.system
import nidaqmx.constants
import matplotlib.pylab as plt
import numpy as np
import time
from scipy import signal
from scipy.signal import lfilter
import pywt


fig = plt.figure('Real-time Analysis')
ax1 = fig.add_subplot(311)
ax2 = fig.add_subplot(312)
ax3 = fig.add_subplot(313)

'''Data collecting'''
Data_collecting_time=1 #second
fs = 2000 #sample rate
nfft =Data_collecting_time*fs #data collected

'''Filter'''
low_pass=500 #low pass filter
powerline=50 #north filer
pband=5 #north filter band

'''FFT Plot'''
FFT_low=1  #FFT plot
FFT_high=100

t = np.arange(0, Data_collecting_time, 1/fs)
freqs = np.linspace(0, fs/2, int(nfft/2+1))
Axis=int(input("input Channel number(0-Y,1-Z,2-X,3-Trigger,4-Yquspin,5-Zquspin):"))
b,a = signal.butter(2,[low_pass/fs],'low')


def Implement_Notch_Filter(time, band, freq, ripple, order, filter_type, data):
    from scipy.signal import iirfilter
    fs   = 1/time
    nyq  = fs/2.0
    low  = freq - band/2.0
    high = freq + band/2.0
    low  = low/nyq
    high = high/nyq
    b, a = iirfilter(order, [low, high], rp=ripple, btype='bandstop',
                     analog=False, ftype=filter_type)
    filtered_data = lfilter(b, a, data)
    return filtered_data


with nidaqmx.Task() as task:
    # DAQmx Configure Code
        task.ai_channels.add_ai_voltage_chan("cDAQ9184-1CC98AAMod4/ai0:5",
                                             terminal_config=nidaqmx.constants.TerminalConfiguration.RSE,
                                             min_val=-10.0, max_val=10.0, units=nidaqmx.constants.VoltageUnits.VOLTS)
        task.timing.cfg_samp_clk_timing(fs,active_edge=nidaqmx.constants.Edge.RISING,
                                        sample_mode=nidaqmx.constants.AcquisitionType.CONTINUOUS,samps_per_chan=nfft)

        while True:
            t1 = (int(round(time.time() * 1000)))
            data = task.read(number_of_samples_per_channel=nfft)[Axis] #choose channel
            t2 = (int(round(time.time() * 1000)))
            data=np.array(data)/2.7*1000

            tdata = data
            tdata -= np.mean(tdata)
            tdata=Implement_Notch_Filter(1/fs,pband,powerline,10,2,'butter',tdata)
            tdata = Implement_Notch_Filter(1 / fs, pband, 100, 10, 2, 'butter', tdata)
            tdata = Implement_Notch_Filter(1 / fs, pband, 150, 10, 2, 'butter', tdata)
            tdata = Implement_Notch_Filter(1 / fs, pband, 200, 10, 2, 'butter', tdata)

            tdata = signal.filtfilt(b, a, tdata)
            ffto = np.fft.fft(tdata)
            ffto = np.abs(ffto)
            ffto = ffto[0:int(nfft / 2 + 1)]

            ax1.clear()
            ax2.clear()
            ax3.clear()

            ax1.plot(np.arange(len(data))/fs, data)
            ax2.plot(freqs[FFT_low:FFT_high], ffto[FFT_low:FFT_high])

            wavename = 'cgau8'
            totalscal = 256
            fc = pywt.central_frequency(wavename)
            cparam = 2 * fc * totalscal
            scales = cparam / np.arange(totalscal, 1, -1)
            [cwtmatr, frequencies] = pywt.cwt(tdata, scales, wavename, 1.0 / fs)

            plt.contourf(t, frequencies, abs(cwtmatr))
            plt.ylabel(u"Frequency(Hz)")
            plt.xlabel(u"Time(s)")
            plt.subplots_adjust(hspace=0.4)

            plt.yscale('log')
            ax1.grid()
            plt.xlabel('Time(s)')
            plt.title('Frequency(Hz)'+' Channel number= '+str(Axis))
            fig.show(0)
            plt.pause(0.0000001)
            t3 = (int(round(time.time() * 1000)))
            print('t2-t1 = {}ms, t3-t2 ={}ms'.format(t2 - t1, t3 - t2))
            print(data)


