package at.fhooe.sail.vis.environment;
import java.util.Arrays;

/**
 @brief stores and initializes Data (_sensorName, _timestamp & measured values)
 */
public class EnvData {

    private String mSensorName;
    private long mTimestamp;
    private int[] mValues;

    public EnvData(String _sensorName, long _timestamp, int[] _values) {
        mSensorName = _sensorName;
        mTimestamp = _timestamp;
        mValues = _values;
    }

    public String getSensorName() {
        return mSensorName;
    }

    public long getTimestamp() {
        return mTimestamp;
    }

    public int[] getValues() {
        return mValues;
    }

    @Override
    public String toString() {
        return "Sensor: " + mSensorName +
               ", Timestamp: " + mTimestamp +
               ", Values: " + Arrays.toString(mValues);
    }
}