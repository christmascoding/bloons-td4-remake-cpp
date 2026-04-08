package
{
   import flash.display.MovieClip;
   
   internal class Track extends MovieClip
   {
      
      public var nodes:Array;
      
      public var entry:EntryPoint;
      
      public var exit:ExitPoint;
      
      public var verified:Boolean;
      
      public function Track()
      {
         super();
         this.init();
      }
      
      public function init() : *
      {
         this.nodes = new Array();
         this.verified = false;
      }
   }
}

