package barbershop;
//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 2 - Sleeping Barber
//March 12, 2008

/**
 * Utilities for causing a thread to sleep,
 * a barber to doze off, or a barber to do
 * a little work.
 * @author Silberschatz
 */
public class BarberUtilities
{
	/**
	 * Nap between zero and NAP_TIME seconds.
	 */
	public static void doze_off() {
		wait_for(NAP_TIME);
	}

	/**
	 * Nap between zero and duration seconds.
	 * @param duration - The amount of time to doze off in seconds.
	 */
	public static void doze_off(int duration){
		BarberUtilities.wait_for(duration);
	}

	/**
	 * Peform some work for zero to NAP_TIME seconds.
	 */
	public static void do_some_work(){
		BarberUtilities.wait_for(NAP_TIME);
	}

	/**
	 * Perform some work between zero and duration seconds.
	 * @param duration - The amount of time to work in seconds.
	 */
	public static void do_some_work(int duration){
		BarberUtilities.wait_for(duration);
	}

	/**
	 * Nap between zero and duration seconds.
	 * @param duration - The amount of time to wait for in seconds.
	 */
	public static void wait_for(int duration) {
        	int sleeptime = (int) (duration * Math.random() );
        	try { Thread.sleep(sleeptime*1000); }
        	catch (InterruptedException e) {}
	}

	/**
	 * Default number of seconds to sleep.
	 */
	private static final int NAP_TIME = 5;
}
