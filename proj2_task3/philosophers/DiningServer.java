//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 3 - Dining Philosophers
//April 9, 2008

package philosophers;

/**
 * Interface required to be implemented for this assignment, defining the actions that philosophers can take.
 * @author mark
 *
 */
public interface DiningServer {
	
	/**
	 * Called by philosopher when it wishes to eat.
	 * @param philospher_number Which philosopher initiated the taking of chopsticks
	 */
	public void take_chopsticks(int philospher_number);
	
	/**
	 * Called by a philosopher when it is finished eating.
	 * @param philosopher_number Which philosopher initiated the returning of chopsticks.
	 */
	public void return_chopsticks(int philosopher_number);
}
