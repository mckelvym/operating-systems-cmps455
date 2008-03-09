package barbershop;
//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 2 - Sleeping Barber
//March 12, 2008

/**
 * The busy barber of The Barber Shop who likes to nap when
 * no one else is around.
 * @author mark
 */
public class Barber implements Runnable{

	/**
	 * Description for intercom announcements.
	 */
	private String m_name;

	/**
	 * The barber shop associated with this barber.
	 */
	private BarberShop m_barber_shop;

	/**
	 * The waiting room where the customers wait for the barber.
	 */
	private WaitingRoom m_room;

	/**
	 * Creates a new barber that will check the waiting room for customers
	 * after he has finished with another customer or napping.
	 * @param barber_shop The barber shop associated with this barber.
	 * @param room The waiting room where customers wait for the barber.
	 */
	public Barber(BarberShop barber_shop, WaitingRoom room){
		m_barber_shop = barber_shop;
		m_room = room;
		m_name = "Barber";
	}

	/**
	 * Barber starts a new day at work by cleaning up before hand. Then,
	 * for what seems like forever, he checks the waiting room for customers.
	 * If no one is there, he naps, and is awakened when someone comes in.
	 * If someone is there, he calls the next person in and gives them a
	 * haircut.
	 */
	public void run(){
		BarberShop.announce(m_name, "Time for another day at work.");
		BarberUtilities.wait_for(m_barber_shop.m_barber_initial_delay_max); // initial "cleanup" for the barber

		while(true){
			Customer customer = m_room.next_customer_please();
			BarberShop.announce(m_name, "Hello customer #" + customer.get_customer_number() + "!");
			BarberShop.announce(m_name, "Did you know that I serviced " + (customer.get_customer_number()-1) + " customers before you?");
			BarberUtilities.do_some_work(m_barber_shop.m_barber_work_max_interval);
			customer.got_hair_cut();
			BarberShop.announce(m_name, "Thank you, come again, customer #" + (customer.get_customer_number()) + ".\n");
		}
	}
}
