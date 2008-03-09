package barbershop;
//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 2 - Sleeping Barber
//March 12, 2008

import gnu.getopt.*;

/**
 * Driver for the Sleeping Barber's problem.
 * @author mark
 */
public class Driver extends Thread{

	/**
	 * Program name.
	 */
	private String prog_name = "Driver";

	/**
	 * The barber shop this driver is associated with.
	 */
	private BarberShop m_barber_shop;

	/**
	 * Starts the simulation of the Sleeping Barber's problem.
	 * @param args Arguments from the command line.
	 */
	public static void main(String args[]){
		new Driver(args).start();
	}

	/**
	 * Checks any arguments passed from the command line and starts up the simulation.
	 * @param args Arguments from the command line.
	 */
	public Driver(String args[]){
		m_barber_shop = new BarberShop();
		m_barber_shop.init();

		// parse commandline arguments and options.
		int c;
		String arg;
		boolean usage_error = false;
		Getopt g = new Getopt(prog_name, args, "c:hi:n:w:?");
		while ((c = g.getopt()) != -1 && !usage_error){
			switch(c){
			case 'c':
				arg = g.getOptarg();
				m_barber_shop.m_customer_creation_max_interval = Integer.parseInt(arg);
				break;
			case 'i':
				arg = g.getOptarg();
				m_barber_shop.m_barber_initial_delay_max = Integer.parseInt(arg);
				break;
			case 'n':
				arg = g.getOptarg();
				m_barber_shop.m_num_chairs = Integer.parseInt(arg);
				break;
			case 'w':
				arg = g.getOptarg();
				m_barber_shop.m_barber_work_max_interval = Integer.parseInt(arg);
				break;
			case 'h':
				usage_error = true;
			case '?':
				usage_error = true;
			default:
				usage_error = true;
			}
		}
		if(usage_error)
			print_usage();
	}

	/**
	 * Starts the simulation.
	 */
	public void run(){
		BarberShop.announce("Barber", "The Barber Shop is open for business!");
		BarberShop.announce("Fly on the wall", "There are "
				+ m_barber_shop.m_num_chairs + " chairs available.");
		BarberShop.announce("Fly on the wall", "I predict the following:\n"
				+ "\t- Customers will come in every "
					+ m_barber_shop.m_customer_creation_max_interval
					+ " seconds, at most.\n"
				+ "\t- The barber is going to take "
					+ m_barber_shop.m_barber_initial_delay_max
					+ " seconds to get ready, at most.\n"
				+ "\t- The barber is going to take "
					+ m_barber_shop.m_barber_work_max_interval
					+ " seconds to complete a haircut, at most.\n"
				+ "\tOf course, I may be wrong..\n");

		// make a new waiting room
		WaitingRoom waiting_room = new WaitingRoom(m_barber_shop);

		// make a new Barber associated with the waiting room.
		Barber barber = new Barber(m_barber_shop, waiting_room);



		// startup the barber's working thread
		(new Thread(barber)).start();

		// infinitely create new customers
		while(true){
			// start a new customer
			(new Thread(new Customer(waiting_room))).start();

			// interval to create new customers
			BarberUtilities.wait_for(m_barber_shop.m_customer_creation_max_interval);
		}
	}

	/**
	 * Command line argument usage information.
	 */
	public void print_usage(){
		System.out.println("Usage for " + prog_name + ":\n"
			+ "\t[-c #]\t\tMax interval between customers coming to the shop ["
				+ m_barber_shop.m_customer_creation_max_interval + " seconds].\n"
			+ "\t[-i #]\t\tMax initial delay before barber checks for customers ["
				+ m_barber_shop.m_barber_initial_delay_max + " seconds].\n"
			+ "\t[-n #]\t\tSize of the waiting room (number of chairs) ["
				+ m_barber_shop.m_num_chairs + "].\n"
			+ "\t[-w #]\t\tMax amount of time it takes for the barber to complete his work ["
				+ m_barber_shop.m_barber_work_max_interval + " seconds].\n"
		);

		System.exit(0);
	}
}
