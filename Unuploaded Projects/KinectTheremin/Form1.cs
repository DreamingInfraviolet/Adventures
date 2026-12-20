using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Threading;
using GlmSharp;


namespace KinectTheremin
{
    public partial class Form1 : Form
    {
        KinectWrapper kinect;
        DepthHandler depthHandler;
        Thread audioThread;
        AudioPlayer audioPlayer;

        public Form1()
        {
            InitializeComponent();

            // Create audio thread and start it
            audioPlayer = new AudioPlayer();
            audioThread = new Thread(audioPlayer.run);
            audioThread.Start();

            // Create sensor depth handler.
            depthHandler = new DepthHandler(audioPlayer,
                new vec3((float)vx.Value, (float)vy.Value, (float)vz.Value),
                new vec3((float)fx.Value, (float)fy.Value, (float)fz.Value));
            kinect = new KinectWrapper(depthHandler.acceptPointCloud, this);
        }

        private void label1_Click(object sender, EventArgs e)
        {

        }

        private void label7_Click(object sender, EventArgs e)
        {

        }

        private void panel1_Paint(object sender, PaintEventArgs e)
        {

        }

        public void updateDepthBitmap(Bitmap bitmap)
        {
            DepthVideo.Image = bitmap;
            DepthVideo.Refresh();
        }

        private void vx_ValueChanged(object sender, EventArgs e)
        {
            depthHandler.volumePosition.x = (float)vx.Value;
        }

        private void vy_ValueChanged(object sender, EventArgs e)
        {
            depthHandler.volumePosition.y = (float)vy.Value;
        }

        private void vz_ValueChanged(object sender, EventArgs e)
        {
            depthHandler.volumePosition.z = (float)vz.Value;
        }

        private void fx_ValueChanged(object sender, EventArgs e)
        {
            depthHandler.frequencyPosition.x = (float)fx.Value;
        }

        private void fy_ValueChanged(object sender, EventArgs e)
        {
            depthHandler.frequencyPosition.y = (float)fy.Value;
        }

        private void fz_ValueChanged(object sender, EventArgs e)
        {
            depthHandler.frequencyPosition.z = (float)fz.Value;
        }
    }
}
