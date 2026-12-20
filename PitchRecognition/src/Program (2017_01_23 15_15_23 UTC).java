import java.io.BufferedReader;
import java.io.File;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.concurrent.BlockingQueue;
import java.util.concurrent.LinkedBlockingQueue;
import java.util.concurrent.TimeUnit;
import java.util.stream.Stream;

import javax.sound.sampled.AudioFormat;
import javax.sound.sampled.AudioInputStream;
import javax.sound.sampled.LineUnavailableException;
import javax.sound.sampled.UnsupportedAudioFileException;

import be.tarsos.*;

import be.tarsos.dsp.AudioDispatcher;
import be.tarsos.dsp.AudioEvent;
import be.tarsos.dsp.AudioProcessor;
import be.tarsos.dsp.io.jvm.AudioDispatcherFactory;
import be.tarsos.dsp.io.jvm.AudioPlayer;
import be.tarsos.dsp.pitch.PitchDetectionHandler;
import be.tarsos.dsp.pitch.PitchDetectionResult;
import be.tarsos.dsp.pitch.PitchProcessor.PitchEstimationAlgorithm;
import be.tarsos.dsp.pitch.PitchProcessor;
import javax.sound.sampled.AudioInputStream;

class Note {
	public enum Name { C, CS, D, DS, E, F, FS, G, GS, A, AS, B };

	public Name name;
	public int octave;
	public float frequency;
	public float probability;
	
	public Note(float pitch, float probability) {
		int midi = frequencyToMidi(pitch);
		this.name = midiToName(midi);
		this.octave = midiToOctave(midi);
		this.frequency = pitch;
		this.probability = probability;
	}
	
	@Override
	public String toString() {
		return name.toString() + octave + " (" + frequency + "hz" + ", p=" + probability + ")";
	}
	
	public final static int base_a4 = 440;
	
	static int frequencyToMidi(float frequency) {
		return (int)Math.round(12*(Math.log(frequency/base_a4) / Math.log(2)))+57;
	}
	
	static Name midiToName(int midi) {
		return Name.values()[midi % 12];
	}
	
	static int midiToOctave(int midi) {
		return midi / 12;
	}
}

/*

class Pipeline extends Thread {
	
	ArrayList<PipelineLink> pipeline = new ArrayList<>();
	BlockingQueue<Object> inputQueue = new LinkedBlockingQueue<Object>();
	boolean shouldRun = true;
	
	@Override
	public void run() {
		while(shouldRun) {
			try {
				Object obj = inputQueue.poll(100, TimeUnit.MILLISECONDS);
				
				for(int i = 0; i < pipeline.size(); ++i) {
					if(obj == null) {
						break;
					}
					obj = pipeline.get(i).proccess(obj);
				}
			} catch (InterruptedException e) {
				e.printStackTrace();
			}
		}
	}
	
	void put(Object element) throws InterruptedException {
		inputQueue.put(element);
	}
	
	void addPipelineLink(PipelineLink link) {
		pipeline.add(link);
	}
	
	void askToStop() {
		shouldRun = false;
	}
}

interface PipelineLink {
	Object proccess(Object object);
}

class PitchFilterLink implements PipelineLink {
	@Override
	public Object proccess(Object object) {
		Note note = (Note)object;

		if(note.probability < 0.85f)
			return null;
		
		return note;
	}
}

class PitchProcessorLink implements PipelineLink {
	@Override
	public Object proccess(Object object) {		
		Note note = (Note)object;

		System.out.println(note);
		return null;
	}
}
*/

class ContextSlice {
	public int contextLeft;
	public int contextRight;
	public ArrayList<Object> slice;
}

class BlockingBufferedQueue {
	Object[] array;
	int elements = 0;
	Object syncWaitWhileFull = new Object();
	Object syncWaitWhileNotFull = new Object();
	
	public BlockingBufferedQueue(int size) {
		array = new Object[size];
	}
	
	void put(Object obj) throws InterruptedException {
		synchronized(syncWaitWhileFull) {
			// Wait while buffer is full
			if(elements == array.length)
				syncWaitWhileFull.wait();
			
			// Insert element
			++elements;
			array[array.length - elements] = obj;
			
			// If a thread is waiting for a full array, signal
			if(elements == array.length)
				flush();
		}
	}
	
	Object[] get() throws InterruptedException {
		synchronized(syncWaitWhileNotFull) {
			// If we don't have enough elements to give a full array, wait.
			if(elements < array.length)
				syncWaitWhileNotFull.wait();
			
			Object[] answer = Arrays.copyOfRange(array, array.length - elements, array.length);
			elements = 0;
			
			// Notify thread that buffer is free if one is waiting
			syncWaitWhileFull.notify();	
			
			return answer;
		}
	}
	
	void flush() {
		syncWaitWhileNotFull.notify();
	}
}


class StreamContextPass {
	private BlockingBufferedQueue queue;
	private int contextLeft, contextRight;
	private boolean done = false;
	
	public StreamContextPass(BlockingQueue<Object> input, int maxContext) {
		queue = new BlockingBufferedQueue(maxContext * 2 + 1);
	}
	
	public void put(Object obj) throws InterruptedException {
		input.put(obj);
	}
		
	public ContextSlice take() throws InterruptedException {
		input
	}
	
	public void signalEnd() {
		done = true;
	}
}



class PipelineQueue
{
	private volatile boolean mIsOpen = true;
	private boolean isBufferUpToDate = false;
	ArrayList<Object> mBuffer = new ArrayList<>();
	BlockingQueue<Object> mInputQueue = new LinkedBlockingQueue<Object>();
	
	public void put(Object object) throws InterruptedException {
		if(!mIsOpen)
			throw new InterruptedException("Attempting to write to closed stream");
		
		mInputQueue.put(object);
	}
	
	public Object take() throws InterruptedException {
		return mInputQueue.take();
	}
	
	public Object poll() {
		return mInputQueue.poll();
	}
	
	public Object poll(long timeout) throws InterruptedException {
		return mInputQueue.poll(timeout, TimeUnit.MILLISECONDS);	
	}
	
	// Peek at an element at an index.
	// 0 -> head
	// 1 -> element after head
	// -1 -> element before head (previous element polled)
	public Object peek(int index) {
		
	}
	
	public boolean isOpen() {
		return mIsOpen;
	}
	
	public void close() {
		mIsOpen = false;
	}
}

class Pipeline extends Thread {
	
	ArrayList<PipelineLink> pipeline = new ArrayList<>();
	BlockingQueue<Object> inputQueue = new LinkedBlockingQueue<Object>();
	boolean shouldRun = true;
	
	@Override
	public void run() {
		while(shouldRun) {
			try {
				Object obj = inputQueue.poll(100, TimeUnit.MILLISECONDS);
				
				for(int i = 0; i < pipeline.size(); ++i) {
					if(obj == null) {
						break;
					}
					obj = pipeline.get(i).proccess(obj);
				}
			} catch (InterruptedException e) {
				e.printStackTrace();
			}
		}
	}
	
	void put(Object element) throws InterruptedException {
		inputQueue.put(element);
	}
	
	void addPipelineLink(PipelineLink link) {
		pipeline.add(link);
	}
	
	void askToStop() {
		shouldRun = false;
	}
}

interface PipelineLink {
	Object proccess(Object object);
}

class PitchFilterLink implements PipelineLink {
	@Override
	public Object proccess(Object object) {
		Note note = (Note)object;

		if(note.probability < 0.85f)
			return null;
		
		return note;
	}
}

class PitchProcessorLink implements PipelineLink {
	@Override
	public Object proccess(Object object) {		
		Note note = (Note)object;

		System.out.println(note);
		return null;
	}
}







public class Program {

	public static void main(String[] args) {
		try {
			
			int sampleRate = 44100;
			
			//File file = new File("cmajor.mp3");
			File file = new File("clair_de_lune.mp3");
			// This crap is buggy :/
			AudioDispatcher d = AudioDispatcherFactory.fromPipe(file.getAbsolutePath(), sampleRate, 1024, 100);
			
			Pipeline pipeline = new Pipeline();
				pipeline.addPipelineLink(new PitchFilterLink());
			pipeline.addPipelineLink(new PitchProcessorLink());
			pipeline.start();

			PitchDetectionHandler pitchHandler = new PitchDetectionHandler() {
				
				@Override
				public void handlePitch(PitchDetectionResult pitchDetectionResult, AudioEvent audioEvent) {
					try {
						pipeline.put(new Note(pitchDetectionResult.getPitch(), pitchDetectionResult.getProbability()));
					} catch (InterruptedException e) {
						e.printStackTrace();
					}
				}
			};
			
			PitchEstimationAlgorithm pitchAlgorithm = PitchEstimationAlgorithm.YIN;
			AudioProcessor processor = new PitchProcessor(pitchAlgorithm, sampleRate,1024, pitchHandler);
			
			d.addAudioProcessor(processor);
			d.addAudioProcessor(new AudioPlayer(d.getFormat()));
			
			d.run();
			pipeline.askToStop();
			System.out.println("Running finished");
			
		} catch (LineUnavailableException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
	}

}
