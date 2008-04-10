//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 3 - Dining Philosophers
//April 9, 2008

package philosophers;

/**
 * A philosopher that desires to eat. 
 * @author mark
 *
 */
public class Philosopher implements Runnable {
	
	/**
	 * The table that this philosopher sits at.
	 */
	private DiningPhilosophers table;
	
	/**
	 * The chair this philosopher is sitting in.
	 */
	private int num;

	/**
	 * Creates a new philosopher sitting at the table 't' in chair 'i'.
	 * @param t The table the philosopher is sitting at.
	 * @param i The chair the philosopher is sitting in.
	 */
	public Philosopher(DiningPhilosophers t, int i) {
		table = t;
		num = i;
	}
	
	/**
	 * Starts the endless process of the philosopher thinking, getting hungry, and attempting to eat.
	 */
	public void run() {
		table.start_sim_counter();
		while (true) {
			SleepUtilities.wait_for(Common.SLEEP_AMOUNT);
			Common.print("P" + num + " getting hungry.");
			table.take_chopsticks(num);
		}
	}
}
