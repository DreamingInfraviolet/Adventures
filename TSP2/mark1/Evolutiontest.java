import java.util.Random;


/* TO DO
 * try to solve tsp using an evolutionary algorithm 
 * create an array for the current tour 82 in length
 * mutate the array until the distance is as small as possible(randomly switch two)
 * run for how ever long you want 
 * first elements must be equal to end element. every other element 
 * must only have one appearance
 * check against the previous generations to check if distance is less than before
 * if this distance increase destroy that generation and revert to previous
 * if the total distance <= target print out the string and test it in the checker
 * make sure you keep track of the previous generation distance and path
 * 
 */


public class Evolutiontest 
{
	public static final double R = 6372.8; // In kilometers
	public static int[] path = new int[80];
	public static double distance = 1000000;
	private static Town[] towns = new Town[80];
	public static double[][] distances = new double[80][80];

	public static void main(String args[])
	{
		{
			FileIO reader = new FileIO();
			String[] inputs = reader.load("alltowns.txt");
	
			String[][] town = new String[80][4];
			for(int count = 0; count < 80; count++)
			{
				inputs[count] = inputs[count].trim();
				town[count] = inputs[count].split(",");
			}
	
			for(int count = 0; count < 80; count++)
			{
				towns[count] = new Town(town[count][1], Double.parseDouble(town[count][2]),
										Double.parseDouble(town[count][3]));
			}
		}

		for(int row = 0; row < 80; row++)
		{
			for(int column = 0; column < 80; column++)
			{
				distances[row][column] = haversine(towns[row].getx(), towns[row].gety(), towns[column].getx(), towns[column].gety());
			}
		}

		// Populate path array from 1 to 80
		for(int count = 0; count < 80; count++)
		{
			path[count] = count + 1;
		}
		// Shuffle path array
		shuffleArray();

		for(int x = 0; x < 100; x++)
		{
			for(int count = 0; count < 999999999; count ++)
			{
				mutate();
			}
		}
	}

	public static void shuffleArray()
	{
		Random randomshuffle = new Random();
		for (int count = path.length - 1; count > 0; count--)
		{
			int index = randomshuffle.nextInt(count + 1);
			int a = path[index];
			path[index] = path[count];
			path[count] = a;
		}
	}

	public static void mutate()
	{
		int randoma = (int) Math.floor(Math.random()*80);
		int randomb = (int) Math.floor(Math.random()*80);

		while(randomb == randoma)
		{
			randomb = (int) Math.floor(Math.random()*80);
		}
		int temp = path[randoma];
		path[randoma] = path[randomb];
		path[randomb] = temp;

		double newdistance = calculateDistance(path);

		if(newdistance < distance)
		{
			distance = newdistance;
			System.out.println("New Distance: " + distance);
			printPath(path);
		}
		else //swap back
		{
			temp = path[randoma];
			path[randoma] = path[randomb];
			path[randomb] = temp;
		}

	}

	public static double calculateDistance(int [] temppath)
	{
		double tempdistance = 0;
		for(int count = 0; count < 79; count++)
		{
			tempdistance += distances[temppath[count]-1][temppath[count + 1]-1];
		}
		
		///I think you forgot to add the distancfe from the last town back to the first.
		///Adding it here...
		tempdistance += distances[temppath[0]-1][temppath[79]-1];
		
		return tempdistance;
	}
	
	public static void printPath(int[] path)
	{
		for(int i = 0; i < path.length; ++i)
			System.out.print(""+(path[i])+(i==79? "":"."));
		System.out.println();
	}

	public static double haversine(double lat1, double lon1, double lat2, double lon2) 
	{
		double dLat = Math.toRadians(lat2 - lat1);
		double dLon = Math.toRadians(lon2 - lon1);
		lat1 = Math.toRadians(lat1);
		lat2 = Math.toRadians(lat2);

		double a = Math.sin(dLat / 2) * Math.sin(dLat / 2) + Math.sin(dLon / 2) * Math.sin(dLon / 2) * Math.cos(lat1) * Math.cos(lat2);
		double c = 2 * Math.asin(Math.sqrt(a));
		return R * c;
	}
}
