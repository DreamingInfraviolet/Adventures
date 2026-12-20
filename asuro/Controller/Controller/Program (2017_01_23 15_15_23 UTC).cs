using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using Emgu.CV;

namespace Controller
{
    class Program
    {
        static void Main(string[] args)
        {
            AsuroPort port = new AsuroPort(true);
            //port.sendCmd(new CmdSpeed(CmdSpeed.Direction.Forwards, CmdSpeed.Direction.Forwards, 100, 100));
            port.ReadTimeout = -1;
            while(true) Console.WriteLine("read: " + port.ReadLine());
        }
    }
}