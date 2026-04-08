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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol656")]
   public dynamic class GlueSplatter extends Bullet
   {
      
      public function GlueSplatter()
      {
         super();
         addFrameScript(0,this.frame1,1,this.frame2,2,this.frame3,9,this.frame10);
      }
      
      internal function frame1() : *
      {
         stop();
      }
      
      internal function frame2() : *
      {
         hitRadius = 40;
      }
      
      internal function frame3() : *
      {
         hitRadius = 0;
      }
      
      internal function frame10() : *
      {
         stop();
      }
   }
}

