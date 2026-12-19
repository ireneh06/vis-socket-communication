package at.fhooe.sail.vis.socket;

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.Socket;
import java.util.Scanner;

/**
   @brief TCP Socket Client, connect to server and enables message exchange
 */
public class Primitive_SocketClient {

    /**
     @brief connects to server and enables communication with Server, displays the received replies
     @param _ip IP address of server
     @param _port Port on which the server is listening
     @throws IOException if connection or communication fails
     */
	public Primitive_SocketClient(String _ip, int _port) throws IOException {
        Socket activeSocket = new Socket(_ip, _port);
        InputStream in = activeSocket.getInputStream();
        OutputStream out = activeSocket.getOutputStream();

        //Read input from Console
        byte[] buffer = new byte[1024];
        Scanner scan = new Scanner(System.in);

        while (true) {
            System.out.println("Input: ");
            String msg = scan.nextLine();
            if(msg.length() == 0){
                System.out.println("no empty messages!");
                continue;
            } else {
                if(msg.equalsIgnoreCase("quit")){
                    System.out.println("shutting down client ...");
                    break;
                }
                // Send message to Server
                out.write(msg.getBytes());
                out.flush();

                int rVal = in.read(buffer);
                //check <0 and == 0
                String reply = new String(buffer, 0, rVal);
                System.out.println("message from Server: " + reply);
            }
        }
        out.close();
        in.close();
        activeSocket.close();
	}

	/**
	*@brief entry point, checks arguments and starts the socket
	 *@param _argv Arguments
	 @throws IOException if connecting doesn't work
	 */
	public static void main(String[] _argv) throws IOException {
        System.out.println("Starting Primitive_SocketClient ...");
        if(_argv.length != 2){
            System.out.println("Usage: Primitive_SocketClient <IP> <Port>");
            return;
        }

        int port = Integer.parseInt(_argv[1]);
		Primitive_SocketClient client = new Primitive_SocketClient(_argv[0], port);

        System.out.println("Stopping Primitive_SocketClient ...");
    }
}