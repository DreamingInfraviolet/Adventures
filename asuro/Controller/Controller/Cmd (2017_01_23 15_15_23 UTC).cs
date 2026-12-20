namespace Controller
{
    public interface Cmd
    {
        byte b1(); //First byte (command code)
        byte b2(); //Second byte (param 1)
        byte b3(); //Third byte (param 2)
    }

    public class CmdSpeed : Cmd
    {
        public enum Direction { Forwards, Backwards };

        public Direction leftDir;
        public Direction rightDir;
        public byte leftSpeed;
        public byte rightSpeed;

        public CmdSpeed(Direction leftDir_ = Direction.Forwards,
                        Direction rightDir_ = Direction.Forwards,
                        byte leftSpeed_ = 0, byte rightSpeed_ = 0)
        {
            leftDir = leftDir_;
            rightDir = rightDir_;
            leftSpeed = leftSpeed_;
            rightSpeed = rightSpeed_;
        }

        public byte b1()
        {
            byte code = (byte)0x80;
            code |= (byte)((leftDir == Direction.Forwards) ? 8 : 0);
            code |= (byte)((rightDir == Direction.Forwards) ? 4 : 0);
            return code;
        }

        public byte b2() { return leftSpeed; }

        public byte b3() { return rightSpeed; }
    }

    public class CmdLed : Cmd
    {
        public enum StatusLed { OFF, GREEN, RED, YELLOW };
        public bool left, right, front;
        public StatusLed status;

        public CmdLed(bool left_ = false, bool right_ = false, bool front_ = false, StatusLed status_ = StatusLed.OFF)
        {
            left = left_;
            right = right_;
            front = front_;
            status = status_;
        }

        public byte b1()
        {
            byte code = (byte)0xA0;
            code |= (byte)(left ? 16 : 0);
            code |= (byte)(right ? 8 : 0);
            code |= (byte)(front ? 4 : 0);
            code |= (byte)(status);
            return code;
        }

        public byte b2() { return 0; }

        public byte b3() { return 0; }
    }
}