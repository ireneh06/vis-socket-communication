package at.fhooe.sail.vis.socket;
import at.fhooe.sail.vis.environment.IEnvService;
import at.fhooe.sail.vis.environment.EnvData;

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.Socket;
import java.util.Scanner;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.List;

/**
 @brief establishes connection to c++ server, sends Requests to get SensorData and closes the Socket at the end
 */
public class Environment_SocketClient implements IEnvService, AutoCloseable {

    private Socket activeSocket;
    private InputStream in;
    private OutputStream out;

    public Environment_SocketClient() throws IOException {
        this("127.0.0.1", 4949);
    }

    /**
    * @brief Establishes a connection to the C++ server
    * @param _ip IP address of the server
    * @param _port Port of the server
    * @throws IOException if the connection cannot be established
    */
    public Environment_SocketClient(String _ip, int _port) throws IOException {
        activeSocket = new Socket(_ip, _port);

        in = activeSocket.getInputStream();
        out = activeSocket.getOutputStream();

        System.out.println("Connected to server: " + _ip + ":" + _port);
    }
    /**
     @brief send a request and receive the complete response
     @param _request available requests
     @return response from server
     */
    private String sendRequest(String _request) throws IOException {

        out.write(_request.getBytes());
        out.flush();

        StringBuilder response = new StringBuilder();
        int receivedByte;

        // Read until the message terminator '#'
        while ((receivedByte = in.read()) != -1) {
            if (receivedByte == '#') {
                return response.toString();
            }
            response.append((char) receivedByte);
        }

        throw new IOException("Server closed the connection");
    }
    /**
     @brief Requests all available sensor types
     @return Array of all sensor types
     @throws RuntimeException if request fails
     */
    @Override
    public String[] reqEnvDataTypes() {

        try {
            String response = sendRequest("reqEnvDataTypes()#");

            return response.split(";");

        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }
    /**
     @brief Request data from one specific sensor
     @param _type Name of sensor
     @return EnvData contains the data
     @throws RuntimeException if request fails
     */
    @Override
    public EnvData reqEnvData(String _type) {
        try {
            String response = sendRequest("reqEnvData(" + _type + ")#");

            String[] parts = response.split("\\|", 2);

            long timestamp = Long.parseLong(parts[0]);

            String[] valueStrings = parts[1].split(";");

            int[] values = new int[valueStrings.length];


            for (int i = 0; i < valueStrings.length; i++) {
                values[i] = Integer.parseInt(valueStrings[i]);
            }

            return new EnvData(_type, timestamp, values);

        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }

    /**
     @brief requests all sensordata
     @return Array of all sensors
     @throws RuntimeException if the request fails
     */
    @Override
    public EnvData[] reqAll() {
        try {
            String response = sendRequest("reqAll()#");

            String[] parts = response.split("\\|");

            long timestamp = Long.parseLong(parts[0]);

            List<EnvData> result = new ArrayList<>();

            // Process the data of each sensor
            for (int i = 1; i < parts.length; i++) {

                String[] sensorParts = parts[i].split(";");

                String sensorName = sensorParts[0];

                int[] values = new int[sensorParts.length - 1];

                for (int j = 1; j < sensorParts.length; j++) {
                    values[j - 1] = Integer.parseInt(sensorParts[j]);
                }

                result.add(new EnvData(sensorName, timestamp, values));
            }

            return result.toArray(new EnvData[0]);

        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }

    /**
    * @brief Closes the socket connection
    * @throws IOException if closing the socket fails
    */
    @Override
    public void close() throws IOException {
        if (activeSocket != null && !activeSocket.isClosed()) {
            activeSocket.close();
        }
    }

    /**
     @brief connects to server and displays sensor data continously
     @para _argv Commandline Arguments
     @throws IOException if connection can't be established
     */
    public static void main(String[] _argv) throws IOException {

        System.out.println("Starting Environment_SocketClient ...");

        Environment_SocketClient client = new Environment_SocketClient();

        IEnvService service = client;

        // Continuously printing out the Sensor Data
        while (true) {

            String[] sensors = service.reqEnvDataTypes();

            for (String sensor : sensors) {

                EnvData dataO = service.reqEnvData(sensor);

                System.out.print(dataO);
                System.out.println();

            }

            System.out.println();

            EnvData[] dataOs = service.reqAll();

            for (EnvData dataO : dataOs) {
                System.out.println(dataO);
            }

            try {
                Thread.sleep(1000);

            } catch (Exception e) {
                e.printStackTrace();
            }
        }
    }
}