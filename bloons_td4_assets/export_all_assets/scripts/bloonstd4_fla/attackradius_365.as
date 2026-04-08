package bloonstd4_fla
{
   import flash.accessibility.*;
   import flash.display.*;
   import flash.errors.*;
   import flash.events.*;
   import flash.external.*;
   import flash.filters.*;
   import flash.geom.*;
   import flash.media.*;
   import flash.net.*;
   import flash.system.*;
   import flash.text.*;
   import flash.text.ime.*;
   import flash.ui.*;
   import flash.utils.*;
   
   [Embed(source="/_assets/assets.swf", symbol="symbol1512")]
   public dynamic class attackradius_365 extends MovieClip
   {
      
      public var cantplace:MovieClip;
      
      public function attackradius_365()
      {
         super();
         addFrameScript(0,this.frame1,1,this.frame2);
      }
      
      internal function frame1() : *
      {
         stop();
         this.cantplace.visible = false;
      }
      
      internal function frame2() : *
      {
         stop();
         this.cantplace.visible = true;
      }
   }
}

