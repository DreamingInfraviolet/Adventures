namespace KinectTheremin
{
    partial class Form1
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.splitContainer1 = new System.Windows.Forms.SplitContainer();
            this.panel1 = new System.Windows.Forms.Panel();
            this.label4 = new System.Windows.Forms.Label();
            this.label5 = new System.Windows.Forms.Label();
            this.fz = new System.Windows.Forms.NumericUpDown();
            this.label6 = new System.Windows.Forms.Label();
            this.fy = new System.Windows.Forms.NumericUpDown();
            this.label8 = new System.Windows.Forms.Label();
            this.fx = new System.Windows.Forms.NumericUpDown();
            this.label7 = new System.Windows.Forms.Label();
            this.label3 = new System.Windows.Forms.Label();
            this.vz = new System.Windows.Forms.NumericUpDown();
            this.label2 = new System.Windows.Forms.Label();
            this.vy = new System.Windows.Forms.NumericUpDown();
            this.label1 = new System.Windows.Forms.Label();
            this.vx = new System.Windows.Forms.NumericUpDown();
            this.DepthVideo = new System.Windows.Forms.PictureBox();
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer1)).BeginInit();
            this.splitContainer1.Panel1.SuspendLayout();
            this.splitContainer1.Panel2.SuspendLayout();
            this.splitContainer1.SuspendLayout();
            this.panel1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.fz)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.fy)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.fx)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.vz)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.vy)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.vx)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.DepthVideo)).BeginInit();
            this.SuspendLayout();
            // 
            // splitContainer1
            // 
            this.splitContainer1.Dock = System.Windows.Forms.DockStyle.Fill;
            this.splitContainer1.Location = new System.Drawing.Point(0, 0);
            this.splitContainer1.Name = "splitContainer1";
            // 
            // splitContainer1.Panel1
            // 
            this.splitContainer1.Panel1.Controls.Add(this.panel1);
            // 
            // splitContainer1.Panel2
            // 
            this.splitContainer1.Panel2.Controls.Add(this.DepthVideo);
            this.splitContainer1.Size = new System.Drawing.Size(1051, 521);
            this.splitContainer1.SplitterDistance = 266;
            this.splitContainer1.TabIndex = 0;
            // 
            // panel1
            // 
            this.panel1.Controls.Add(this.label4);
            this.panel1.Controls.Add(this.label5);
            this.panel1.Controls.Add(this.fz);
            this.panel1.Controls.Add(this.label6);
            this.panel1.Controls.Add(this.fy);
            this.panel1.Controls.Add(this.label8);
            this.panel1.Controls.Add(this.fx);
            this.panel1.Controls.Add(this.label7);
            this.panel1.Controls.Add(this.label3);
            this.panel1.Controls.Add(this.vz);
            this.panel1.Controls.Add(this.label2);
            this.panel1.Controls.Add(this.vy);
            this.panel1.Controls.Add(this.label1);
            this.panel1.Controls.Add(this.vx);
            this.panel1.Location = new System.Drawing.Point(105, 25);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(158, 244);
            this.panel1.TabIndex = 2;
            this.panel1.Paint += new System.Windows.Forms.PaintEventHandler(this.panel1_Paint);
            // 
            // label4
            // 
            this.label4.AutoSize = true;
            this.label4.Location = new System.Drawing.Point(19, 114);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(57, 13);
            this.label4.TabIndex = 19;
            this.label4.Text = "Frequency";
            // 
            // label5
            // 
            this.label5.AutoSize = true;
            this.label5.Location = new System.Drawing.Point(19, 185);
            this.label5.Name = "label5";
            this.label5.Size = new System.Drawing.Size(12, 13);
            this.label5.TabIndex = 18;
            this.label5.Text = "z";
            // 
            // fz
            // 
            this.fz.DecimalPlaces = 2;
            this.fz.Increment = new decimal(new int[] {
            1,
            0,
            0,
            131072});
            this.fz.Location = new System.Drawing.Point(60, 183);
            this.fz.Minimum = new decimal(new int[] {
            100,
            0,
            0,
            -2147483648});
            this.fz.Name = "fz";
            this.fz.Size = new System.Drawing.Size(83, 20);
            this.fz.TabIndex = 17;
            this.fz.Value = new decimal(new int[] {
            1,
            0,
            0,
            65536});
            this.fz.ValueChanged += new System.EventHandler(this.fz_ValueChanged);
            // 
            // label6
            // 
            this.label6.AutoSize = true;
            this.label6.Location = new System.Drawing.Point(20, 159);
            this.label6.Name = "label6";
            this.label6.Size = new System.Drawing.Size(12, 13);
            this.label6.TabIndex = 16;
            this.label6.Text = "y";
            // 
            // fy
            // 
            this.fy.DecimalPlaces = 2;
            this.fy.Increment = new decimal(new int[] {
            1,
            0,
            0,
            131072});
            this.fy.Location = new System.Drawing.Point(61, 157);
            this.fy.Minimum = new decimal(new int[] {
            100,
            0,
            0,
            -2147483648});
            this.fy.Name = "fy";
            this.fy.Size = new System.Drawing.Size(83, 20);
            this.fy.TabIndex = 15;
            this.fy.ValueChanged += new System.EventHandler(this.fy_ValueChanged);
            // 
            // label8
            // 
            this.label8.AutoSize = true;
            this.label8.Location = new System.Drawing.Point(19, 132);
            this.label8.Name = "label8";
            this.label8.Size = new System.Drawing.Size(12, 13);
            this.label8.TabIndex = 14;
            this.label8.Text = "x";
            // 
            // fx
            // 
            this.fx.DecimalPlaces = 2;
            this.fx.Increment = new decimal(new int[] {
            1,
            0,
            0,
            131072});
            this.fx.Location = new System.Drawing.Point(60, 130);
            this.fx.Minimum = new decimal(new int[] {
            100,
            0,
            0,
            -2147483648});
            this.fx.Name = "fx";
            this.fx.Size = new System.Drawing.Size(83, 20);
            this.fx.TabIndex = 13;
            this.fx.Value = new decimal(new int[] {
            1,
            0,
            0,
            -2147483648});
            this.fx.ValueChanged += new System.EventHandler(this.fx_ValueChanged);
            // 
            // label7
            // 
            this.label7.AutoSize = true;
            this.label7.Location = new System.Drawing.Point(19, 5);
            this.label7.Name = "label7";
            this.label7.Size = new System.Drawing.Size(42, 13);
            this.label7.TabIndex = 12;
            this.label7.Text = "Volume";
            this.label7.Click += new System.EventHandler(this.label7_Click);
            // 
            // label3
            // 
            this.label3.AutoSize = true;
            this.label3.Location = new System.Drawing.Point(19, 76);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(12, 13);
            this.label3.TabIndex = 5;
            this.label3.Text = "z";
            // 
            // vz
            // 
            this.vz.DecimalPlaces = 2;
            this.vz.Increment = new decimal(new int[] {
            1,
            0,
            0,
            131072});
            this.vz.Location = new System.Drawing.Point(60, 74);
            this.vz.Minimum = new decimal(new int[] {
            100,
            0,
            0,
            -2147483648});
            this.vz.Name = "vz";
            this.vz.Size = new System.Drawing.Size(83, 20);
            this.vz.TabIndex = 4;
            this.vz.Value = new decimal(new int[] {
            1,
            0,
            0,
            65536});
            this.vz.ValueChanged += new System.EventHandler(this.vz_ValueChanged);
            // 
            // label2
            // 
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(20, 50);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(12, 13);
            this.label2.TabIndex = 3;
            this.label2.Text = "y";
            // 
            // vy
            // 
            this.vy.DecimalPlaces = 2;
            this.vy.Increment = new decimal(new int[] {
            1,
            0,
            0,
            131072});
            this.vy.Location = new System.Drawing.Point(61, 48);
            this.vy.Minimum = new decimal(new int[] {
            100,
            0,
            0,
            -2147483648});
            this.vy.Name = "vy";
            this.vy.Size = new System.Drawing.Size(83, 20);
            this.vy.TabIndex = 2;
            this.vy.ValueChanged += new System.EventHandler(this.vy_ValueChanged);
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(19, 23);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(12, 13);
            this.label1.TabIndex = 1;
            this.label1.Text = "x";
            this.label1.Click += new System.EventHandler(this.label1_Click);
            // 
            // vx
            // 
            this.vx.DecimalPlaces = 2;
            this.vx.Increment = new decimal(new int[] {
            1,
            0,
            0,
            131072});
            this.vx.Location = new System.Drawing.Point(60, 21);
            this.vx.Minimum = new decimal(new int[] {
            100,
            0,
            0,
            -2147483648});
            this.vx.Name = "vx";
            this.vx.Size = new System.Drawing.Size(83, 20);
            this.vx.TabIndex = 0;
            this.vx.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.vx.ValueChanged += new System.EventHandler(this.vx_ValueChanged);
            // 
            // DepthVideo
            // 
            this.DepthVideo.Dock = System.Windows.Forms.DockStyle.Fill;
            this.DepthVideo.Location = new System.Drawing.Point(0, 0);
            this.DepthVideo.Margin = new System.Windows.Forms.Padding(0);
            this.DepthVideo.Name = "DepthVideo";
            this.DepthVideo.Size = new System.Drawing.Size(781, 521);
            this.DepthVideo.TabIndex = 0;
            this.DepthVideo.TabStop = false;
            // 
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(1051, 521);
            this.Controls.Add(this.splitContainer1);
            this.Name = "Form1";
            this.Text = "Form1";
            this.splitContainer1.Panel1.ResumeLayout(false);
            this.splitContainer1.Panel2.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer1)).EndInit();
            this.splitContainer1.ResumeLayout(false);
            this.panel1.ResumeLayout(false);
            this.panel1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.fz)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.fy)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.fx)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.vz)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.vy)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.vx)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.DepthVideo)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.SplitContainer splitContainer1;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.NumericUpDown vx;
        private System.Windows.Forms.PictureBox DepthVideo;
        private System.Windows.Forms.Panel panel1;
        private System.Windows.Forms.Label label3;
        private System.Windows.Forms.NumericUpDown vz;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.NumericUpDown vy;
        private System.Windows.Forms.Label label7;
        private System.Windows.Forms.Label label4;
        private System.Windows.Forms.Label label5;
        private System.Windows.Forms.NumericUpDown fz;
        private System.Windows.Forms.Label label6;
        private System.Windows.Forms.NumericUpDown fy;
        private System.Windows.Forms.Label label8;
        private System.Windows.Forms.NumericUpDown fx;
    }
}

