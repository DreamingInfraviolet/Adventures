using System;
using System.IO.Ports;

namespace Controller
{
    public class AsuroPort : SerialPort
    {
        /** If autoInitAsuro is true, it will open the correct port automatically (with user input if needed). */
        public AsuroPort(bool autoInitAsuro) : base()
        {
            if (autoInitAsuro)
            {
                initPortName();
                BaudRate = 2400;
                Parity = Parity.None;
                StopBits = StopBits.One;
                ReadTimeout = 4000;
                DataBits = 8;
                Open();
            }
        }

        /** Initialises from a COM port if one exists. Prompts user if there are multiple options. */
        private void initPortName()
        {
            Console.WriteLine("Creating transmission port.");
            string[] portList = SerialPort.GetPortNames();

            if (portList.Length == 0)
                throw new Exception("No ports available for transmission! Did you insert the IR transciever?");
            else if (portList.Length == 1)
                PortName = portList[0];
            else
            {
                //Prompt for input
                Console.WriteLine("Please choose a port:");
                for (int i = 0; i < portList.Length; ++i)
                    Console.WriteLine(i + ": " + portList[i]);

                //Get input
                string portName;

                while (true)
                {
                    try
                    {
                        int index = int.Parse(Console.ReadLine().Trim());
                        portName = portList[index];
                        break;
                    }
                    catch (Exception e)
                    {
                        Console.Write("Error getting input: " + e.Message + "\nPlease try again!\n");
                    }
                }

                PortName = portName;
            }
            Console.WriteLine("Retrieved port " + PortName);
        }

        public void sendCmd(Cmd cmd)
        {
            byte[] buffer = new byte[] { cmd.b1(), cmd.b2(), cmd.b3() };
            Write(buffer, 0, 3);
        }
    }

}
