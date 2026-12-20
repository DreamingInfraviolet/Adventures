
public class Oscillators {

  
  public Oscillators(){
  }
  
  
  public  float geoSaw(float fhz, float Fs, int n){
    float wave;
    wave=2*((n*fhz/Fs)%1)-1;
    return wave;  
  }

  //generate a sawtooth using additive synthesis
  //but this is expensive
  public  float addSaw(float fhz, float Fs, int n){
  float wave=0;
  float Amp;
  float harmonicScale;

  float pi=(float)(Math.PI);
  int K=(int) Math.floor(Fs*0.5/fhz);
  //System.out.println(K);
  
  
  float harmonic;

  for (int k=1;k<K;k++){
    Amp=(float) Math.pow(k, -1);
    //Amp=1.5*Amp/pi;
    harmonic=sinWave(k*fhz, Fs,n);
    harmonicScale=harmonic*Amp;
    wave=wave+harmonicScale;
    }
  return wave;  
  }

  //method to generate a sinewave
  public  float sinWave(float freqHz, float SampFreq, int n){    
    float wave;
    float pi=(float)(Math.PI);
    float SampPeriod=(float) 1/SampFreq;
    wave=(float)(Math.sin((float) 2*pi*n*freqHz*SampPeriod));
    return wave;
  }
}