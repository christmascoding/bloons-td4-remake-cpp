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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol627")]
   public dynamic class MoabMissile extends Bullet
   {
      
      public function MoabMissile()
      {
         super();
         addFrameScript(0,this.frame1,1,this.frame2,2,this.frame3,14,this.frame15);
      }
      
      internal function frame1() : *
      {
         stop();
      }
      
      internal function frame2() : *
      {
         if(parent)
         {
            parent.parent.bombSnd.play(0,1);
            hitRadius *= 6;
         }
      }
      
      internal function frame3() : *
      {
         hitRadius = -1;
      }
      
      internal function frame15() : *
      {
         stop();
      }
   }
}

