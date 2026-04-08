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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol621")]
   public dynamic class Pineapple extends Bullet
   {
      
      public var pineSnd:SoundChannel;
      
      public function Pineapple()
      {
         super();
         addFrameScript(66,this.frame67,68,this.frame69,80,this.frame81);
      }
      
      internal function frame67() : *
      {
         exploded = true;
         if(parent)
         {
            this.pineSnd = parent.parent.pineappleSnd.play(0,1);
         }
      }
      
      internal function frame69() : *
      {
         hitRadius = -1;
      }
      
      internal function frame81() : *
      {
         stop();
         DeleteMe();
      }
   }
}

