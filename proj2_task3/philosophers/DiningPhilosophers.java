//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 3 - Dining Philosophers
//April 9, 2008

package philosophers;
import java.util.concurrent.locks.*;

/**
 * The "table" that the philosophers are sitting at. 
 * This class also handles philosophers taking and 
 * returning chopsticks, as well as final print 
 * information about the simulation.
 * @author mark
 *
 */
public class DiningPhilosophers extends Thread implements DiningServer{
	
	/**
	 * The states of the philosophers.
	 */
	private int m_states[];
	
	/**
	 * The number of times each philosopher has eaten.
	 */
	private int m_eat_count[];
	
	/**
	 * The lock for accessing philosopher's states.
	 */
	private Lock m_lock;
	
	/**
	 * The lock for activating the sim counter.
	 */
	private Lock m_sim_counter_lock;
	
	/**
	 * Condition variables associated with the philosophers.
	 */
	private Condition[] m_conditions;
	
	/**
	 * Sim counter object to keep track of simulation steps.
	 */
	private SimCounter m_sim_counter;
	
	/**
	 * Keeps track of if the simulation clock has started.
	 */
	private boolean m_sim_counter_started;
	
	/**
	 * The count of simulation steps.
	 */
	private int m_sim_count; 

	/**
	 * Create a new DiningPhilosophers object.
	 *
	 */
	public DiningPhilosophers() {
		m_states = new int[Common.NUM_PHILOSOPHERS];
		m_eat_count = new int[Common.NUM_PHILOSOPHERS];
		m_lock = new ReentrantLock();
		m_sim_counter_lock = new ReentrantLock();
		m_conditions = new Condition[Common.NUM_PHILOSOPHERS];
		m_sim_counter = new SimCounter();
		m_sim_counter_started = true; //false;
		m_sim_count = 0;

		for (int i = 0; i < Common.NUM_PHILOSOPHERS; i++){
			m_conditions[i] = m_lock.newCondition();
			m_states[i] = Common.States.THINKING;
			m_eat_count[i] = 0;
		}
	}

	/**
	 * Start the simulation counter.
	 *
	 */
	public void start_sim_counter(){
		m_sim_counter_lock.lock();
		if(!m_sim_counter_started){
			m_sim_counter.start();
			m_sim_counter_started = true;
		}
		m_sim_counter_lock.unlock();
	}
	
	/**
	 * Called before program exits, displays summary information.
	 */
	public void run(){
		m_lock.lock();
		Common.print("\nSimulation ended after " + (m_sim_count) + " steps...");
		for (int i = 0; i < Common.NUM_PHILOSOPHERS; i++){
			Common.print("P" + i + " got to eat " + m_eat_count[i] + " times.");
		}
		Runtime.getRuntime().halt(0);
	}

	/**
	 * Method that a philosopher uses to acquire chopsticks.
	 */
	public void take_chopsticks(int philosopher_number) {
		m_lock.lock();
		Common.print("P" + philosopher_number + " changed state to HUNGRY");
		m_states[philosopher_number] = Common.States.HUNGRY;
		m_lock.unlock();
		
		Common.print("P" + philosopher_number + " checking for chopsticks.");
		test(philosopher_number);
		
		m_lock.lock();
		try{
			if (m_states[philosopher_number] != Common.States.EATING){
				Common.print("P" + philosopher_number + " couldn't get chopsticks.");
				m_conditions[philosopher_number].await();
			}
		}
		catch(InterruptedException e){
			e.printStackTrace();
		}
		finally{
			m_lock.unlock();
		}	
		
		SleepUtilities.wait_for(2*(Common.SLEEP_AMOUNT));
		Common.print("P" + philosopher_number + " is done eating.");
		return_chopsticks(philosopher_number);
		
		m_lock.lock();
		m_conditions[philosopher_number].signal();
		m_lock.unlock();
	}
	
	/**
	 * Method that a philosopher uses to release chopsticks.
	 */
	public void return_chopsticks(int philosopher_number){
		int left = (philosopher_number+(Common.NUM_PHILOSOPHERS-1))%Common.NUM_PHILOSOPHERS;
		int right = (philosopher_number+1)%Common.NUM_PHILOSOPHERS;

		m_lock.lock();
		Common.print("P" + philosopher_number + " changed state to THINKING.");
		m_states[philosopher_number] = Common.States.THINKING;
		m_conditions[philosopher_number].signal();
		m_lock.unlock();
		
		test(left);
		test(right);
		Common.print("P" + philosopher_number + " returned chopsticks.");
	}
	
	/**
	 * Test the states of neighboring philosophers to know if current
	 * philosopher can get chopsticks or not.
	 * @param philosopher_number
	 */
	private void test(int philosopher_number){
		int left = (philosopher_number+(Common.NUM_PHILOSOPHERS-1))%Common.NUM_PHILOSOPHERS;
		int right = (philosopher_number+1)%Common.NUM_PHILOSOPHERS;
		
		m_lock.lock();
		m_sim_count++;
		if((m_states[left] != Common.States.EATING) &&
				(m_states[philosopher_number] == Common.States.HUNGRY) &&
				(m_states[right] != Common.States.EATING)){
			Common.print("P" + philosopher_number + " changed state to EATING.");
			m_states[philosopher_number] = Common.States.EATING;
			m_eat_count[philosopher_number]++;
			m_conditions[philosopher_number].signal();
		}
		m_lock.unlock();
	}
	
	/**
	 * Keeps track of simulation steps
	 * @author mark
	 *
	 */
	private class SimCounter extends Thread{
		
		/**
		 * The number of simulation steps.
		 */
		public int m_sim_count = 0;
		
		/**
		 * Sleep amount.
		 */
		private double m_sleep;
		
		/**
		 * Create a new simulation counter object.
		 *
		 */
		public SimCounter(){
			if (Common.SLEEP_AMOUNT > 1.3)
				m_sleep = (Common.SLEEP_AMOUNT * 200);
			else
				m_sleep = (Common.SLEEP_AMOUNT * 20);
		}
		
		/**
		 * Starts the simulation counter.
		 */
		public void run(){
			while(true){
				m_sim_count++;
				try{
					Thread.sleep((long)(m_sleep * Math.random()));
				}
				catch(InterruptedException e){
					e.printStackTrace();
				}
			}
		}
	}
}
