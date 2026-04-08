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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol716")]
   public dynamic class DartExplode extends Bullet
   {
      
      public function DartExplode()
      {
         super();
         addFrameScript(2,this.frame3,6,this.frame7);
      }
      
      internal function frame3() : *
      {
         hitRadius = -1;
      }
      
      internal function frame7() : *
      {
         stop();
         DeleteMe();
      }
   }
}

