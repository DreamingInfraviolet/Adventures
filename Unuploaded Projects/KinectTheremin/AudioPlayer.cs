using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using NAudio;
using NAudio.Wave;
using System.Threading;

namespace KinectTheremin
{
    public abstract class WaveProvider32 : IWaveProvider
    {
        WaveFormat waveFormat;
        int sample;

        public WaveProvider32() : this(44100, 1)
        {
        }

        public WaveProvider32(int sampleRate, int channels)
        {
            SetWaveFormat(sampleRate, channels);
        }

        public void SetWaveFormat(int sampleRate, int channels)
        {
            this.waveFormat = WaveFormat.CreateIeeeFloatWaveFormat(sampleRate, channels);
        }

        public int Read(float[] buffer, int offset, int sampleCount)
        {
            int sampleRate = WaveFormat.SampleRate;
            for (int n = 0; n < sampleCount; n++)
            {
                if (sample == 0)
                {
                    updateParameters();
                }

                buffer[n + offset] = generateWave((float) sample / sampleRate);
                sample = (sample + 1) % sampleRate;
            }
            return sampleCount;
        }

        public int Read(byte[] buffer, int offset, int count)
        {
            WaveBuffer waveBuffer = new WaveBuffer(buffer);
            int samplesRequired = count / 4;
            int samplesRead = Read(waveBuffer.FloatBuffer, offset / 4, samplesRequired);
            return samplesRead * 4;
        }

        public abstract float generateWave(float t);

        protected abstract void updateParameters();

        public WaveFormat WaveFormat
        {
            get { return waveFormat; }
        }
    }

    public class SineWaveProvider32 : WaveProvider32
    {
        public SineWaveProvider32()
        {
            NewFrequency = 0;
            NewAmplitude = 0; // let's not hurt our ears            
        }

        public float NewFrequency { get; set; }
        public float NewAmplitude { get; set; }

        private float frequency, amplitude;
        
        public override float generateWave(float t)
        {
            return (float)(NewAmplitude * Math.Sin((2 * Math.PI * t * NewFrequency)));
        }

        protected override void updateParameters()
        {
            frequency = NewFrequency;
            amplitude = NewAmplitude;
        }
    }

    class AudioPlayer
    {
        static readonly object locker = new object();

        private float mFrequency;
        private float mVolume;

        public float frequency
        {
            get { return mFrequency; }
            set { lock (locker) { mFrequency = value; } }
        }

        public float volume
        {
            get { return mVolume; }
            set { lock (locker) { mVolume = value; } }
        }


        public void run()
        {
            var sineWaveProvider = new SineWaveProvider32();
            sineWaveProvider.SetWaveFormat(16000, 1); // 16kHz mono
            mFrequency = 500;
            mVolume = 1.0f;
            var waveOut = new WaveOut();
            waveOut.Init(sineWaveProvider);
            waveOut.Play();

            while (true)
            {
                lock (locker)
                {
                    sineWaveProvider.NewFrequency = mFrequency;
                    sineWaveProvider.NewAmplitude = mVolume;
                }
                Thread.Sleep(1);
            }
        }
    }
}
