//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 3 - Dining Philosophers
//April 9, 2008

package philosophers;
import gnu.getopt.*;

/**
 * Starts the dining philosophers simulation.
 * @author mark
 *
 */
public class Driver extends Thread{

	/**
	 * Program name.
	 */
	private String prog_name = "Driver";	
	
	/**
	 * The dining philosophers.
	 */
	private Thread philosopher_threads[];
	
	/**
	 * Main method that is executed.
	 * @param args Commandline arguments.
	 */
	public static void main(String[] args) {	
		new Driver(args).start();
	}

	/**
	 * Creates a new driver.
	 * @param args Commandline arguments.
	 */
	public Driver(String[] args){
		// parse commandline arguments and options.
		int c;
		String arg;
		boolean usage_error = false;
		Getopt g = new Getopt(prog_name, args, "hs:?");
		while ((c = g.getopt()) != -1 && !usage_error){
			switch(c){
			case 's':
				arg = g.getOptarg();
				Common.SLEEP_AMOUNT = Double.parseDouble(arg);
				break;
			case 'h':
				usage_error = true;
				break;
			case '?':
				usage_error = true;
				break;
			default:
				usage_error = false;
			}
		}
		if(Common.SLEEP_AMOUNT <= 0.0){
			Common.print("Simulation step value must be > 0.0");
			usage_error = true;
		}
		
		if(usage_error)
			print_usage();

		DiningPhilosophers table = new DiningPhilosophers();
		Philosopher philosophers[] = new Philosopher[Common.NUM_PHILOSOPHERS];
		philosopher_threads = new Thread[Common.NUM_PHILOSOPHERS];

		// Register shutdown hook to print simulation information.
		Runtime.getRuntime().addShutdownHook(table);
	     
		for (int i = 0; i < Common.NUM_PHILOSOPHERS; i++){
			philosophers[i] = new Philosopher(table, i);
			philosopher_threads[i] = new Thread(philosophers[i]);	    	 
		}

	}
	
	/**
	 * Starts the philosopher threads.
	 */
	public void run(){
		for (int i = 0; i < Common.NUM_PHILOSOPHERS; i++)
			philosopher_threads[i].start();
	}
	
	/**
	 * Command line argument usage information.
	 */
	public void print_usage(){
		System.out.println("Usage for " + prog_name + ":\n"
			+ "\t[-s #]\t\tSimulation step value ["
				+ Common.SLEEP_AMOUNT + "].\n"
		);

		System.exit(0);
	}
}
