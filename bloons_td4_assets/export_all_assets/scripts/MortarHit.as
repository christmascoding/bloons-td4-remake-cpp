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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol622")]
   public dynamic class MortarHit extends Bullet
   {
      
      public function MortarHit()
      {
         super();
         addFrameScript(0,this.frame1,6,this.frame7,14,this.frame15);
      }
      
      internal function frame1() : *
      {
         exploded = true;
         if(parent)
         {
            parent.parent.pineappleSnd.play(0,1);
         }
      }
      
      internal function frame7() : *
      {
         hitRadius = -1;
      }
      
      internal function frame15() : *
      {
         stop();
         DeleteMe();
      }
   }
}

