using System;
using Microsoft.VisualStudio.TestTools.UnitTesting;
using Controller;

namespace Test
{
    [TestClass]
    public class UnitTest1
    {
        [TestMethod]
        public void TestCmd()
        {
            AsuroPort port = new AsuroPort(true);
            Console.WriteLine("Retrieved port " + port.PortName);
            int waitMs = 3000;

            //Speed test
            Console.WriteLine("Speed left medium forward");
            port.sendCmd(new CmdSpeed(leftSpeed_: 128));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Speed left high forward");
            port.sendCmd(new CmdSpeed(leftSpeed_: 255));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Speed right medium forward");
            port.sendCmd(new CmdSpeed(rightSpeed_: 128));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Speed right high forward");
            port.sendCmd(new CmdSpeed(rightSpeed_: 255));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Speed both medium forward");
            port.sendCmd(new CmdSpeed(leftSpeed_: 128, rightSpeed_: 128));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Speed both high forward");
            port.sendCmd(new CmdSpeed(leftSpeed_: 200, rightSpeed_: 200));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Speed both none");
            port.sendCmd(new CmdSpeed(leftSpeed_: 0, rightSpeed_: 0));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Speed both medium backwards");
            port.sendCmd(new CmdSpeed(leftSpeed_: 128, rightSpeed_: 128,
                leftDir_: CmdSpeed.Direction.Backwards, rightDir_: CmdSpeed.Direction.Backwards));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Speed both none");
            port.sendCmd(new CmdSpeed(leftSpeed_: 0, rightSpeed_: 0));
            System.Threading.Thread.Sleep(waitMs);

            System.Threading.Thread.Sleep(waitMs);

            //LED test
            Console.WriteLine("Led back left");
            port.sendCmd(new CmdLed(true));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Led back right");
            port.sendCmd(new CmdLed(false, true));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Led front");
            port.sendCmd(new CmdLed(false, false, true));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Led status red");
            port.sendCmd(new CmdLed(false, false, false, CmdLed.StatusLed.RED));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Led status green");
            port.sendCmd(new CmdLed(false, false, false, CmdLed.StatusLed.GREEN));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Led status yellow");
            port.sendCmd(new CmdLed(false, false, false, CmdLed.StatusLed.YELLOW));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Led all");
            port.sendCmd(new CmdLed(true, true, true, CmdLed.StatusLed.GREEN));
            System.Threading.Thread.Sleep(waitMs);

            Console.WriteLine("Led none");
            port.sendCmd(new CmdLed());
            System.Threading.Thread.Sleep(waitMs);

            port.Close();
            Console.WriteLine("F.I.N.");
        }
    }
}
