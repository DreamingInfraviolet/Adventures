public class LFO {
  
  public LFO() {
  }
  
  public float makelfo(float SR, float rate, float depth, String type,int index){

    float t=(float) index/SR;
    float saw,sawShift,square,tri;
    float outputLFO=0;
    

    float P;
    if (type.equals("triangle")) {
     //see http://en.wikipedia.org/wiki/Triangle_wave for the equation
    P=1/(2*rate); //period of the triangle
    tri=(float)((2/P)*(t-P*Math.floor(0.5+(t/P)))*Math.pow(-1, Math.floor(-0.5+(t/P))));
    outputLFO=depth*tri;
    }
    else if (type.equals("square")) {
      saw=2*((t*rate)%1)-1;
      sawShift=2*((0.5+(t*rate))%1)-1;
      square=saw-sawShift;
      outputLFO=depth*square;
    }
    else if (type.equals("sawtooth")){
      saw=2*((t*rate)%1)-1;
      outputLFO=depth*saw;
    }
    return outputLFO;
  }
}