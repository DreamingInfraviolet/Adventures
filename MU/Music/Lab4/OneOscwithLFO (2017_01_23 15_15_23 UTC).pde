import ddf.minim.*;
import ddf.minim.ugens.*;

//We need minim for AudioSample and Minim
// we must import this package to create an AudioFormat object
import javax.sound.sampled.*;

AudioSample wave;
Oscillators osc1;
AudioFormat format;
Minim minim;


float SR=44100;
int TimeSeconds=3;//5;
int TotalTime=(int) (TimeSeconds*(int) SR);


float[] swave;  //output float array

LFO myLfo;
DPW dpw2;
float osc1Midi=60;
float osc2Octave=-1;
float osc1Hz, osc2Hz, osc2MidiAdj,alfo,oscil1,oscil2,lfopitch;

//parameters for the Low Frequency Oscillator
float LFOrate=2.5; //this is in hertz, typically betwen 0-20Hz
float LFOdepth=17.5; //this is in terms of hertz 
String LFOtype="triangle";
float osc2Detune=1.2;

//set the output amplitude and mix for oscillators
float mix=0.5;
float Amp=10;

void setup() {

  size(512, 200, P3D);

  minim = new Minim(this);
  
  AudioFormat format = new AudioFormat( 44100.0, // sample rate
    16, // sample size in bits
    1, // channels
    true, // signed
    true   // bigEndian
    );

  osc1=new Oscillators();
  swave=new float[TotalTime];
  
  dpw2=new DPW();
  myLfo = new LFO();
  
  //set the frequency of the first oscillator
  osc1Hz=midi2hz(osc1Midi);
  
  //set the frequency for the second oscillator, the dpw
  osc2MidiAdj=osc1Midi+12*osc2Octave;
  if (osc2MidiAdj>128) osc2MidiAdj=osc1Midi;
  else if (osc2MidiAdj<0) osc2MidiAdj=osc1Midi;
  osc2Hz=midi2hz(osc2MidiAdj);
  
  //compute each output sample 
  for (int i=0; i<TotalTime; i++){
    //create the main oscillator waveform (Sawtooth) sample
    oscil1=(Amp/100)*osc1.geoSaw(osc1Hz, SR, i);  
    //set the LFO and the pitch for dpw2
    alfo=myLfo.makelfo(SR, LFOrate, LFOdepth, "triangle", i);
    lfopitch=(osc2Hz+osc2Detune)+alfo;
    //use the lfo pitch for the DPW second oscillator
    oscil2=dpw2.GenOsc(lfopitch,i,SR,"sawtooth");
    //save the output samples as a mix of oscillator1 and the dpw in the swave array
    swave[i]=(Amp/100)*mix*oscil1+(1-mix)*oscil2;
  }
    
//createSample allows you to create an AudioSample by provided 
// either one or two float arrays, which are the sound you want be able to trigger. 
//Creates an AudioSample using the provided sample data and AudioFormat. 
//Buffer size defaults to 1024 -controls the size of the left, right, mix 
//AudioBuffer fields of the returned AudioSample.
  wave = minim.createSample( swave, //swave, //outWave the samples
    format, // the format
    1024     // the output buffer size
    );
}

void draw()
{
  background(0);
  stroke(255);
  // use the mix buffer to draw the waveforms.
  for (int i = 0; i < wave.bufferSize() - 1; i++)
  {
    line(i, 100 - wave.left.get(i)*50, i+1, 100 - wave.left.get(i+1)*50);
  }
}

void keyPressed()
{
  if ( key == 't' ) 
  {
    wave.trigger();
  }
}


float midi2hz(float midi) {
    float hertz;
    float conv;
    
    conv=(float) (midi-69)/12.0;
    hertz=(float)(440.0*(Math.pow(2,conv)));
    return hertz;
  }