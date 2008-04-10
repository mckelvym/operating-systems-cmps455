//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 3 - Dining Philosophers
//April 9, 2008

package philosophers;

/**
 * Utilities for causing a thread to sleep.
 * Note, we should be handling interrupted exceptions
 * but choose not to do so for code clarity.
 * @author silberschatz
 */
public class SleepUtilities
{
	/**
	 * Wait between zero and WAIT_TIME seconds.
	 */
	public static void wait_for() {
		wait_for(WAIT_TIME);
	}

	/**
	 * Wait between zero and duration seconds.
	 * @param duration The max amount of time to nap.
	 */
	public static void wait_for(int duration) {
        int sleeptime = (int) (duration * Math.random() );
        try { Thread.sleep(sleeptime*1000); }
        catch (InterruptedException e) {}
	}
	
	/**
	 * Wait between zero and duration seconds.
	 * @param duration The max amount of time to nap.
	 */
	public static void wait_for(double duration){
		wait_for((int) (duration * Math.random()));
	}

	/**
	 * Default max wait amount.
	 */
	private static final int WAIT_TIME = 2;
}
