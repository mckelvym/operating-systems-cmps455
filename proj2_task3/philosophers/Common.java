//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 3 - Dining Philosophers
//April 9, 2008

package philosophers;

/**
 * Common variables and methods to all classes to use.
 * @author mark
 *
 */
public class Common {
	/**
	 * Simulation step amount (sleep time) as well as max wait amount for philosophers.
	 */
	public static double SLEEP_AMOUNT = 2;
	
	/**
	 * The number of philosophers at the table.
	 */
	public static final int NUM_PHILOSOPHERS = 5;
	
	/**
	 * The states of philosophers.
	 * @author mark
	 *
	 */
	public final class States{
		/**
		 * Philosopher is thinking.
		 */
		public static final int THINKING = 0;
		
		/**
		 * Philosopher is hungry.
		 */
		public static final int HUNGRY = 1;
		
		/**
		 * Philosopher is eating.
		 */
		public static final int EATING = 2;
	}
	
	/**
	 * Common print method which is shorter than typing System.out.println(...);
	 * @param o Object to print.
	 */
	public static void print(Object o){
		System.out.println(o);
	}
}
