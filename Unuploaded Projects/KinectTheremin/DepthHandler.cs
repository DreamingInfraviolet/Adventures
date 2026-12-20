using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using Microsoft.Kinect;
using GlmSharp;

namespace KinectTheremin
{
    static class Util
    {
        public static T Clamp<T>(this T val, T min, T max) where T : IComparable<T>
        {
            if (val.CompareTo(min) < 0) return min;
            else if (val.CompareTo(max) > 0) return max;
            else return val;
        }
    }

    class DepthHandler
    {
        private AudioPlayer player;
        public vec3 volumePosition;
        public vec3 frequencyPosition;

        float minVolume = 0;
        float minFrequency = 10.0f;
        float maxVolume = 1.0f;
        float maxFrequency = 20000.0f;

        float minDistance = 0.5f;
        float maxDistance = 1.5f;

        public DepthHandler(AudioPlayer player, vec3 v, vec3 f)
        {
            this.player = player;
            volumePosition = v;
            frequencyPosition = f;
        }

        public List<CameraSpacePoint> acceptPointCloud(CameraSpacePoint[] points)
        {
            float closestVolume = float.MaxValue;
            float closestFrequency = float.MaxValue;

            int selectedVolume = 0;
            int selectedFrequency = 0;

            for (int i = 0; i < points.Length; ++i)
            {
                vec3 v = new vec3(points[i].X, points[i].Y, points[i].Z);

                if (float.IsInfinity(v.x) || float.IsInfinity(v.y) || float.IsInfinity(v.z))
                    continue;

                var volumeDistance = glm.Distance(volumePosition, v);
                var frequencyDistance = glm.Distance(frequencyPosition, v);

                if (volumeDistance < closestVolume)
                {
                    closestVolume = volumeDistance;
                    selectedVolume = i;
                }

                if (frequencyDistance < closestFrequency)
                {
                    closestFrequency = frequencyDistance;
                    selectedFrequency = i;
                }
            }

            // Stretch to range
            player.frequency = minFrequency + (closestFrequency * (maxFrequency - minFrequency));
            player.volume = minVolume + (closestVolume * (maxVolume - minVolume));

            //Console.WriteLine("dt: " + closestVolume + " dv: " + closestFrequency);
            
            Console.WriteLine("target v: " + volumePosition + " closest v: "
                + points[selectedVolume].X + ", "+ points[selectedVolume].Y + ", "+ points[selectedVolume].Z
                + "  " + "target f: " + frequencyPosition + " closest f: "
                + points[selectedFrequency].X + ", " + points[selectedFrequency].Y + ", " + points[selectedFrequency].Z
                );

            var l = new List<CameraSpacePoint>();
            l.Add(points[selectedVolume]);
            l.Add(points[selectedFrequency]);

            return l;
        }
    }
}
