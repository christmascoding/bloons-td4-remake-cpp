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
   
   public dynamic class balloon extends MovieClip
   {
      
      public var inner:MovieClip;
      
      public function balloon()
      {
         super();
      }
      
      public function Pop() : *
      {
         gotoAndPlay("pop");
      }
   }
}

