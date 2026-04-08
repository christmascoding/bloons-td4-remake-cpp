package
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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol639")]
   public dynamic class LightSabre extends Bullet
   {
      
      public function LightSabre()
      {
         super();
         addFrameScript(0,this.frame1,1,this.frame2,39,this.frame40);
      }
      
      internal function frame1() : *
      {
         visible = false;
      }
      
      internal function frame2() : *
      {
         visible = true;
      }
      
      internal function frame40() : *
      {
         gotoAndStop(1);
      }
   }
}

