using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace AsuroGUI
{
    public partial class Form1 : Form
    {
        Controller.AsuroPort asuro;
        Controller.CmdLed ledStatus = new Controller.CmdLed();
        Controller.CmdSpeed currentSpeed = new Controller.CmdSpeed();

        public Form1()
        {
            InitializeComponent();
            asuro = new Controller.AsuroPort(true);
            leftLedColour.SelectedItem = "Off";
            rightLedColour.SelectedItem = "Off";
            frontLedColour.SelectedItem = "Off";
            statusLedColour.SelectedItem = "Off";
        }

        private void Form1_Load(object sender, EventArgs e)
        {

        }

        private void comboBox1_SelectedIndexChanged(object sender, EventArgs e)
        {
            ledStatus.left = getLedOffOn(sender);
            sendLedStatus();
        }

        private void label1_Click(object sender, EventArgs e)
        {

        }

        private void label2_Click(object sender, EventArgs e)
        {

        }

        private bool getLedOffOn(object comboBox)
        {
            if ("on".Equals(((ComboBox)comboBox).SelectedItem.ToString(), StringComparison.CurrentCultureIgnoreCase))
                return true;
            else
                return false;
        }

        private Controller.CmdLed.StatusLed ledColourFromString(string str)
        {
            if (str.Equals("off", StringComparison.CurrentCultureIgnoreCase))
                return Controller.CmdLed.StatusLed.OFF;
            else if (str.Equals("red", StringComparison.CurrentCultureIgnoreCase))
                return Controller.CmdLed.StatusLed.RED;
            else if (str.Equals("green", StringComparison.CurrentCultureIgnoreCase))
                return Controller.CmdLed.StatusLed.GREEN;
            else if (str.Equals("yellow", StringComparison.CurrentCultureIgnoreCase))
                return Controller.CmdLed.StatusLed.YELLOW;
            else
                throw new Exception("Invalid LED colour");
        }

        private void comboBox3_SelectedIndexChanged(object sender, EventArgs e)
        {
            //status led
            ledStatus.status = ledColourFromString(((ComboBox)sender).SelectedItem.ToString());
            sendLedStatus();
        }

        private void rightLedColour_SelectedIndexChanged(object sender, EventArgs e)
        {
            ledStatus.right = getLedOffOn(sender);
            sendLedStatus();
        }

        private void frontLedColour_SelectedIndexChanged(object sender, EventArgs e)
        {
            ledStatus.front = getLedOffOn(sender);
            sendLedStatus();
        }

        private void splitContainer1_Panel1_Paint(object sender, PaintEventArgs e)
        {
            
        }

        private void sendLedStatus()
        {
            asuro.sendCmd(ledStatus);
        }

        private void sendSpeedCmd()
        {
            asuro.sendCmd(currentSpeed);
        }

        private void label7_Click(object sender, EventArgs e)
        {

        }

        private void BothWheelsSlider_Scroll(object sender, EventArgs e)
        {
            var val = ((TrackBar)sender).Value;
            LeftWheelSlider.Value = val;
            RightWheelSlider.Value = val;
            if (val < 0)
            {
                currentSpeed.leftDir = Controller.CmdSpeed.Direction.Backwards;
                currentSpeed.rightDir = Controller.CmdSpeed.Direction.Backwards;
                val = 255 + val;
            }
            else
            {
                currentSpeed.leftDir = Controller.CmdSpeed.Direction.Forwards;
                currentSpeed.rightDir = Controller.CmdSpeed.Direction.Forwards;
            }
           
            currentSpeed.leftSpeed = (byte)val;
            currentSpeed.rightSpeed = (byte)val;
            sendSpeedCmd();
        }

        private void LeftWheelSlider_Scroll(object sender, EventArgs e)
        {
            var val = ((TrackBar)sender).Value;
            if (((TrackBar)sender).Value < 0)
            {
                currentSpeed.leftDir = Controller.CmdSpeed.Direction.Backwards;
                val = 255 + val;
            }
            else
                currentSpeed.leftDir = Controller.CmdSpeed.Direction.Forwards;
            currentSpeed.leftSpeed = (byte)((TrackBar)sender).Value;
            sendSpeedCmd();
        }

        private void RightWheelSlider_Scroll(object sender, EventArgs e)
        {

            var val = ((TrackBar)sender).Value;
            if (((TrackBar)sender).Value < 0)
            {
                currentSpeed.rightDir = Controller.CmdSpeed.Direction.Backwards;
                val = 255 + val;
            }
            else
                currentSpeed.rightDir = Controller.CmdSpeed.Direction.Forwards;
            currentSpeed.rightSpeed = (byte)((TrackBar)sender).Value;
            sendSpeedCmd();
        }

        private void splitContainer1_Panel2_Paint(object sender, PaintEventArgs e)
        {

        }
    }
}
