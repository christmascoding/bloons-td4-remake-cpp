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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol721")]
   public dynamic class Boomerang extends Bullet
   {
      
      public function Boomerang()
      {
         super();
         addFrameScript(0,this.frame1,1,this.frame2,24,this.frame25);
      }
      
      internal function frame1() : *
      {
         visible = false;
      }
      
      internal function frame2() : *
      {
         visible = true;
      }
      
      internal function frame25() : *
      {
         gotoAndStop(1);
      }
   }
}

