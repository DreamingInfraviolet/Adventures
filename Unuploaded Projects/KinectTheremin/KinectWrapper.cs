using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using Microsoft.Kinect;
using System.Windows.Forms;
using System.Drawing;
using System.IO;
using System.Runtime.InteropServices;

namespace KinectTheremin
{
    class KinectWrapper
    {
        public delegate List<CameraSpacePoint> PointCloudHandler(CameraSpacePoint[] points);

        private KinectSensor mSensor;
        private DepthFrameReader depthReader;
        private PointCloudHandler pointCloudHandler;
        private FrameDescription depthDescription;
        private ushort[] irTmpData;
        private byte[] irPixels;
        private int bpp = 4;

        private Form1 form;

        public KinectWrapper(PointCloudHandler handler, Form1 form)
        {
            mSensor = KinectSensor.GetDefault();
            mSensor.Open();
            depthReader = mSensor.DepthFrameSource.OpenReader();
            depthReader.FrameArrived += depthHandler;
            depthDescription = mSensor.InfraredFrameSource.FrameDescription;

            irTmpData = new ushort[depthDescription.Width * depthDescription.Height];
            irPixels = new byte[depthDescription.Width * depthDescription.Height * bpp];

            pointCloudHandler = handler;

            this.form = form;   
        }

        private void depthHandler(object sender, DepthFrameArrivedEventArgs e)
        {
            bool receivedFrame = false;
            ushort minReliable = 0, maxReliable = 0;

            using (DepthFrame frame = e.FrameReference.AcquireFrame())
            {
                if (frame != null)
                {
                    frame.CopyFrameDataToArray(irTmpData);
                    receivedFrame = true;
                    minReliable = frame.DepthMinReliableDistance;
                    maxReliable = frame.DepthMaxReliableDistance;
                }
            }

            if (receivedFrame)
            {
                // Clamp, with values out of range being set to 0
                for (int i = 0; i < irTmpData.Length; ++i)
                {
                    ushort data = irTmpData[i];
                    if (data < minReliable || data > maxReliable)
                        irTmpData[i] = 0;
                }

                CameraSpacePoint[] points = infraredToCloud(irTmpData);
                var selectedPoints = pointCloudHandler(points);
                
                Bitmap bitmap = depthToBitmap(irTmpData, depthDescription.Width, maxReliable);

                DepthSpacePoint[] selectedPixels = new DepthSpacePoint[selectedPoints.Count];
                mSensor.CoordinateMapper.MapCameraPointsToDepthSpace(selectedPoints.ToArray(), selectedPixels);
                for (int i = 0; i < selectedPixels.Length; ++i)
                {
                    int x = (int)selectedPixels[i].X;
                    int y = (int)selectedPixels[i].Y;

                    int squareSize = 5;

                    int startX = Math.Max(x - squareSize, 0);
                    int startY = Math.Max(y - squareSize, 0);
                    int endX = Math.Min(x + squareSize, bitmap.Width);
                    int endY = Math.Min(y + squareSize, bitmap.Height);

                    // Red for volume, green for frequency
                    Color color = i == 0 ? Color.Red : Color.Green;

                    for (int iX = startX; iX < endX; ++iX)
                    {
                        for (int iY = startY; iY < endY; ++iY)
                        {
                            bitmap.SetPixel(iX, iY, color);
                        }
                    }
                }

                // Update bitmap
                form.Invoke((MethodInvoker)delegate {
                    form.updateDepthBitmap(bitmap);
                });
            }
        }

        private Bitmap depthToBitmap(ushort[] data, int width, ushort maxValue)
        {
            for (int iData = 0, iPixel = 0; iData < data.Length; iPixel += 4, ++iData)
            {
                if (data[iData] == 0)
                {
                    irPixels[iPixel + 0] = 255;
                    irPixels[iPixel + 1] = 0;
                    irPixels[iPixel + 2] = 0;
                    irPixels[iPixel + 3] = 255;
                }
                else
                { 
                    float intensity = (float)data[iData] / maxValue;
                    byte bIntensity = (byte)(intensity * 255);
                    irPixels[iPixel + 0] = bIntensity;
                    irPixels[iPixel + 1] = bIntensity;
                    irPixels[iPixel + 2] = bIntensity;
                    irPixels[iPixel + 3] = 255;
                }
            }

            // I'm a bit suspicious about the unsafe pointer
            return new Bitmap(width, data.Length / width, width * bpp,
                System.Drawing.Imaging.PixelFormat.Format32bppRgb,
                Marshal.UnsafeAddrOfPinnedArrayElement(irPixels, 0));
        }

        private CameraSpacePoint[] infraredToCloud(ushort[] data)
        {
            CameraSpacePoint[] output = new CameraSpacePoint[data.Length];
            mSensor.CoordinateMapper.MapDepthFrameToCameraSpace(data, output);
            
            return output;
        }
    }
}
