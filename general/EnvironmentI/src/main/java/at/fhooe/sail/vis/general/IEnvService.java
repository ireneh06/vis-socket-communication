package at.fhooe.sail.vis.environment;

/**
 @brief interface for Sensordata requests
 */
public interface IEnvService {

    public String[] reqEnvDataTypes();

    public EnvData reqEnvData(String _type);

    public EnvData[] reqAll();

}