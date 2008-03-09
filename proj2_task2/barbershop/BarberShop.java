package barbershop;
//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 2 - Sleeping Barber
//March 12, 2008

/**
 * Common barber shop class.
 * @author mark
 */
public class BarberShop{

	/**
	 * Number of chairs available in The Barber Shop
	 */
	protected int m_num_chairs;

	/**
	 * Max interval between new customers coming to the shop.
	 */
	protected int m_customer_creation_max_interval;

	/**
	 * Max amount of time barber spends giving a haircut.
	 */
	protected int m_barber_work_max_interval;

	/**
	 * Max amount of time from when barber shop opens until barber checks for customers.
	 */
	protected int m_barber_initial_delay_max;

	/**
	 * Creates a new barber shop with the default number of chairs.
	 */
	protected BarberShop(){
	}

	/**
	 * Assign default values to fields.
	 *
	 */
	protected void init(){
		m_num_chairs = 5;
		m_customer_creation_max_interval = 3;
		m_barber_work_max_interval = 5;
		m_barber_initial_delay_max = 4;
	}
	/**
	 * Common broadcasting channel for The Barber Shop's announcements.
	 * @param name Who is making the announcement.
	 * @param message What is the announcement.
	 */
	public static void announce(String name, String message){
		System.out.println(name + ": " + message);
	}
}
